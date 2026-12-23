#include <string.h>

#include "scenes.h"

namespace {

constexpr uint16_t kBackground = 0x0000;
constexpr uint16_t kTextColor = 0xFFFF;
constexpr size_t kMaxChars = 256;  // Longer phrases are truncated.
constexpr size_t kMaxLines = 16;
constexpr int kMargin = 4;
constexpr int kLineGap = 3;
constexpr int kGlyphW = 6;
constexpr int kGlyphH = 8;
constexpr uint8_t kMaxTextSize = 3;

struct Line {
  size_t start;
  size_t length;
};

/// Maps Latin-1 code points to the CP437 glyphs of the built-in font.
char toCp437(uint16_t cp) {
  switch (cp) {
    case 0xE1: return '\xA0';  // á
    case 0xE9: return '\x82';  // é
    case 0xED: return '\xA1';  // í
    case 0xF3: return '\xA2';  // ó
    case 0xFA: return '\xA3';  // ú
    case 0xFC: return '\x81';  // ü
    case 0xF1: return '\xA4';  // ñ
    case 0xD1: return '\xA5';  // Ñ
    case 0xC9: return '\x90';  // É
    case 0xDC: return '\x9A';  // Ü
    case 0xBF: return '\xA8';  // ¿
    case 0xA1: return '\xAD';  // ¡
    // The font lacks these capitals.
    case 0xC1: return 'A';
    case 0xCD: return 'I';
    case 0xD3: return 'O';
    case 0xDA: return 'U';
    default: return '?';
  }
}

size_t decodeUtf8(const char* in, char* out, size_t capacity) {
  size_t n = 0;
  while (*in != '\0' && n < capacity) {
    const uint8_t c = *in++;
    if (c < 0x80) {
      out[n++] = c;
      continue;
    }
    uint16_t cp = ((c & 0xE0) == 0xC0) ? (c & 0x1F) : 0;
    const bool twoBytes = cp != 0;
    while ((static_cast<uint8_t>(*in) & 0xC0) == 0x80) {
      cp = (cp << 6) | (*in++ & 0x3F);
    }
    out[n++] = twoBytes ? toCp437(cp) : '?';
  }
  return n;
}

/// Word wrap. Returns the line count, or 0 if the text does not fit. With splitWords it
/// always succeeds: long words are cut and extra lines are dropped.
size_t wrap(const char* text, size_t length, size_t columns, size_t maxLines, bool splitWords,
            Line* lines) {
  size_t count = 0;
  size_t pos = 0;
  while (pos < length) {
    if (count == maxLines) {
      return splitWords ? count : 0;
    }
    size_t end = pos;
    size_t lastSpace = 0;
    bool hasSpace = false;
    while (end < length && text[end] != '\n' && end - pos < columns) {
      if (text[end] == ' ') {
        lastSpace = end;
        hasSpace = true;
      }
      ++end;
    }
    size_t next = end;
    if (end < length && (text[end] == '\n' || text[end] == ' ')) {
      next = end + 1;
    } else if (end < length) {
      if (hasSpace && lastSpace > pos) {
        end = lastSpace;
        next = lastSpace + 1;
      } else if (!splitWords) {
        return 0;
      }
    }
    lines[count++] = {pos, end - pos};
    pos = next;
  }
  return count;
}

}  // namespace

namespace scenes {

void drawPhrase(Adafruit_GFX& gfx, const char* utf8) {
  gfx.fillScreen(kBackground);

  char text[kMaxChars];
  const size_t length = decodeUtf8(utf8, text, sizeof(text));

  Line lines[kMaxLines];
  size_t count = 0;
  uint8_t size = kMaxTextSize + 1;
  while (count == 0 && size > 1) {
    --size;
    const size_t columns = (gfx.width() - 2 * kMargin) / (kGlyphW * size);
    size_t maxLines = (gfx.height() - 2 * kMargin) / (kGlyphH * size + kLineGap);
    maxLines = min(maxLines, kMaxLines);
    count = wrap(text, length, columns, maxLines, size == 1, lines);
  }

  gfx.cp437(true);
  gfx.setTextWrap(false);
  gfx.setTextSize(size);
  gfx.setTextColor(kTextColor);

  const int lineHeight = kGlyphH * size + kLineGap;
  int y = (gfx.height() - static_cast<int>(count) * lineHeight + kLineGap) / 2;
  for (size_t i = 0; i < count; ++i) {
    const int width = static_cast<int>(lines[i].length) * kGlyphW * size - size;
    gfx.setCursor((gfx.width() - width) / 2, y);
    for (size_t k = 0; k < lines[i].length; ++k) {
      gfx.write(static_cast<uint8_t>(text[lines[i].start + k]));
    }
    y += lineHeight;
  }
}

}  // namespace scenes
