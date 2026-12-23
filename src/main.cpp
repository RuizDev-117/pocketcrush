#include <Adafruit_ST7735.h>
#include <Arduino.h>
#include <SPI.h>

#include "button.h"
#include "config.h"
#include "phrases.h"
#include "scenes.h"
#include "ui_controller.h"

namespace {

static_assert(kPhraseCount > 0, "Add at least one phrase in phrases.h");
static_assert(config::kPressesPerPhrase > 0, "kPressesPerPhrase must be at least 1");

Adafruit_ST7735 tft(&SPI, config::kPinCs, config::kPinDc, config::kPinRst);
GFXcanvas16* frame = nullptr;

UiController ui({config::kPressesPerPhrase, config::kPressTimeoutMs, config::kPhraseDurationMs,
                 kPhraseCount, scenes::kSceneCount, esp_random});

uint32_t sceneStartMs = 0;
uint32_t lastFrameMs = 0;
bool animating = false;

void drawFrame() {
  // Without a frame buffer it draws straight to the panel (flickers, but works).
  Adafruit_GFX& target = frame ? static_cast<Adafruit_GFX&>(*frame) : tft;
  lastFrameMs = millis();
  if (ui.showingPhrase()) {
    scenes::drawPhrase(target, kPhrases[ui.phraseIndex()]);
    animating = false;
  } else {
    animating = scenes::kScenes[ui.sceneIndex()](target, lastFrameMs - sceneStartMs);
  }
  if (frame) {
    tft.drawRGBBitmap(0, 0, frame->getBuffer(), frame->width(), frame->height());
  }
}

TickType_t timeToNextFrame() {
  const uint32_t elapsed = millis() - lastFrameMs;
  // At least one tick, so lower priority tasks always run.
  return elapsed < config::kFrameMs ? pdMS_TO_TICKS(config::kFrameMs - elapsed) : 1;
}

}  // namespace

void setup() {
  SPI.begin(config::kPinSclk, -1, config::kPinMosi, -1);
  tft.initR(INITR_BLACKTAB);
  tft.setSPISpeed(config::kSpiHz);
  tft.setRotation(config::kRotation);

  frame = new GFXcanvas16(tft.width(), tft.height());
  if (frame->getBuffer() == nullptr) {
    delete frame;
    frame = nullptr;
  }
  sceneStartMs = millis();
  drawFrame();

  if (!button::begin()) {
    delay(1000);
    ESP.restart();
  }
}

void loop() {
  bool changed = false;

  // Drain every pending press before drawing, so a burst costs a single redraw.
  uint32_t pressedAt = 0;
  TickType_t wait = timeToNextFrame();
  while (button::waitPress(pressedAt, wait)) {
    changed |= ui.onPress(pressedAt);
    wait = 0;
  }
  if (ui.onTick(millis())) {
    sceneStartMs = millis();
    changed = true;
  }

  if (changed || (animating && millis() - lastFrameMs >= config::kFrameMs)) {
    drawFrame();
  }
}
