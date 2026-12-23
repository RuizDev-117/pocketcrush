#include "pen.h"
#include "scenes.h"

namespace {

constexpr uint16_t kStem = rgb(40, 190, 70);
constexpr uint16_t kLeaf = rgb(90, 230, 90);
constexpr uint16_t kPetal = rgb(255, 60, 120);
constexpr uint16_t kPetalLight = rgb(255, 150, 190);

void draw(Pen& pen) {
  pen.style(kPetalLight, 1);
  pen.moveTo(at(64, 72));
  pen.curveTo(at(61, 54), at(64, 36));
  pen.style(kPetal, 2);
  pen.petal(at(64, 80), at(30, 56), at(98, 56), at(64, 20));
  pen.petal(at(64, 80), at(6, 80), at(56, 58), at(32, 20));
  pen.petal(at(64, 80), at(122, 80), at(72, 58), at(96, 20));
  pen.style(kPetalLight, 1);
  pen.petal(at(64, 78), at(24, 44), at(66, 48), at(49, 12));
  pen.petal(at(64, 78), at(104, 44), at(62, 48), at(79, 12));

  pen.style(kStem, 2);
  pen.moveTo(at(64, 82));
  pen.curveTo(at(60, 120), at(64, 159));

  pen.style(kLeaf, 1);
  pen.leaf(at(63, 154), at(16, 142), at(44, 122), at(20, 92));
  pen.leaf(at(65, 154), at(112, 144), at(84, 126), at(106, 98));
}

}  // namespace

namespace scenes {

bool tulip(Adafruit_GFX& gfx, uint32_t elapsedMs) {
  static uint32_t length = 0;
  return traceDrawing(gfx, elapsedMs, draw, length);
}

}  // namespace scenes
