#include "pen.h"
#include "scenes.h"
#include "trig.h"

namespace {

constexpr uint16_t kStem = rgb(40, 190, 70);
constexpr uint16_t kLeaf = rgb(90, 230, 90);
constexpr uint16_t kPetal = rgb(255, 40, 50);
constexpr uint16_t kPetalLight = rgb(255, 120, 120);

void drawBudSpiral(Pen& pen) {
  constexpr int kSteps = 72;
  constexpr int kStepsPerTurn = 30;
  for (int i = 0; i <= kSteps; ++i) {
    const int angle = i * trig::kTurn / kStepsPerTurn;
    const int radius = 24 + i * 4;
    const Point p{static_cast<int16_t>(64 * 16 + radius * trig::cosine(angle) / trig::kOne),
                  static_cast<int16_t>(36 * 16 + radius * 3 / 4 * trig::sine(angle) / trig::kOne)};
    if (i == 0) {
      pen.moveTo(p);
    } else {
      pen.lineTo(p);
    }
  }
}

void draw(Pen& pen) {
  pen.style(kPetalLight, 1);
  drawBudSpiral(pen);
  pen.coverCircle(at(64, 36), 15);
  pen.coverCircle(at(55, 36), 12);
  pen.coverCircle(at(73, 36), 12);

  pen.style(kPetal, 2);
  pen.petal(at(42, 40), at(42, 86), at(62, 56), at(84, 74));
  pen.petal(at(86, 40), at(94, 84), at(66, 56), at(64, 88));
  pen.petal(at(64, 88), at(6, 88), at(38, 60), at(28, 28));
  pen.petal(at(64, 88), at(122, 88), at(90, 60), at(100, 28));
  pen.petal(at(38, 44), at(38, -10), at(90, -10), at(90, 44));

  pen.style(kLeaf, 1);
  pen.petal(at(62, 88), at(46, 88), at(50, 98), at(36, 100));
  pen.petal(at(66, 88), at(82, 88), at(78, 98), at(92, 100));

  pen.style(kStem, 2);
  pen.moveTo(at(64, 88));
  pen.curveTo(at(60, 124), at(64, 159));

  pen.style(kLeaf, 1);
  pen.leaf(at(62, 142), at(40, 146), at(42, 118), at(16, 118));
  pen.leaf(at(64, 134), at(88, 138), at(86, 110), at(112, 112));
}

}  // namespace

namespace scenes {

bool rose(Adafruit_GFX& gfx, uint32_t elapsedMs) {
  static uint32_t length = 0;
  return traceDrawing(gfx, elapsedMs, draw, length);
}

}  // namespace scenes
