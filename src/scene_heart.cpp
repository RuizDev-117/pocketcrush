#include "config.h"
#include "pen.h"
#include "scenes.h"
#include "trig.h"

namespace {

constexpr uint16_t kHeart = rgb(255, 40, 80);

void draw(Pen& pen) {
  constexpr int kSteps = 96;
  constexpr int kScale = 53;  // 3.3 px per unit, in 1/16 px.
  pen.style(kHeart, 2);
  for (int i = 0; i <= kSteps; ++i) {
    const int a = -i * trig::kTurn / kSteps;
    const int32_t s = trig::sine(a);
    // x = 16 sin^3(a), y = 13 cos(a) - 5 cos(2a) - 2 cos(3a) - cos(4a)
    const int32_t x = 16 * ((s * s / trig::kOne) * s / trig::kOne);
    const int32_t y = 13 * trig::cosine(a) - 5 * trig::cosine(2 * a) - 2 * trig::cosine(3 * a) -
                      trig::cosine(4 * a);
    const Point p{static_cast<int16_t>(64 * 16 + x * kScale / trig::kOne),
                  static_cast<int16_t>(72 * 16 - y * kScale / trig::kOne)};
    if (i == 0) {
      pen.moveTo(p);
    } else {
      pen.lineTo(p);
    }
  }
}

}  // namespace

namespace scenes {

bool heart(Adafruit_GFX& gfx, uint32_t elapsedMs) {
  static uint32_t length = 0;
  if (length == 0) {
    Pen ruler(gfx, 0, 0);
    draw(ruler);
    length = ruler.length();
  }

  constexpr uint32_t kEraseStart = config::kHeartTraceMs + config::kHeartHoldMs;
  const uint32_t t = elapsedMs % (kEraseStart + config::kHeartTraceMs);
  const uint32_t to = t < config::kHeartTraceMs ? length * t / config::kHeartTraceMs : length;
  const uint32_t from = t > kEraseStart ? length * (t - kEraseStart) / config::kHeartTraceMs : 0;

  gfx.fillScreen(0);
  Pen pen(gfx, from, to);
  draw(pen);
  return true;
}

}  // namespace scenes
