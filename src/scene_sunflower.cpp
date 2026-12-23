#include "pen.h"
#include "scenes.h"
#include "trig.h"

namespace {

constexpr uint16_t kStem = rgb(40, 190, 70);
constexpr uint16_t kLeaf = rgb(90, 230, 90);
constexpr uint16_t kPetalFront = rgb(255, 215, 0);
constexpr uint16_t kPetalBack = rgb(255, 130, 0);
constexpr uint16_t kSeedRing = rgb(170, 90, 30);
constexpr uint16_t kSeed = rgb(220, 140, 60);

constexpr int kCenterX = 64;
constexpr int kCenterY = 58;
constexpr int kDiscRadius = 19;
constexpr int kPetals = 14;

Point polar(int radius16, int angle) {
  return {static_cast<int16_t>(kCenterX * 16 + radius16 * trig::cosine(angle) / trig::kOne),
          static_cast<int16_t>(kCenterY * 16 + radius16 * trig::sine(angle) / trig::kOne)};
}

void drawDisc(Pen& pen) {
  pen.style(kSeedRing, 2);
  pen.moveTo(polar(kDiscRadius * 16, 0));
  for (int i = 1; i <= 48; ++i) {
    pen.lineTo(polar(kDiscRadius * 16, i * trig::kTurn / 48));
  }
  pen.style(kSeed, 1);
  // Golden-angle spiral, as in the real seed head: radius grows with sqrt(i).
  int root = 0;
  for (int i = 0; i < 60; ++i) {
    const int target = (2 * i + 1) * 648;  // (36 * sqrt(i + 0.5))^2
    while ((root + 1) * (root + 1) <= target) {
      ++root;
    }
    pen.dot(polar(root, i * 391));
  }
  pen.coverCircle(at(kCenterX, kCenterY), kDiscRadius);
}

void drawPetals(Pen& pen, int offset, int tip) {
  constexpr int kHalfWidth = 56;
  const int mid = (kDiscRadius + tip) * 9;
  for (int i = 0; i < kPetals; ++i) {
    const int angle = offset + i * trig::kTurn / kPetals;
    pen.petal(polar((kDiscRadius - 2) * 16, angle), polar(mid, angle - kHalfWidth),
              polar(mid, angle + kHalfWidth), polar(tip * 16, angle));
  }
}

void draw(Pen& pen) {
  drawDisc(pen);
  pen.style(kPetalFront, 1);
  drawPetals(pen, 0, 50);
  pen.style(kPetalBack, 1);
  drawPetals(pen, trig::kTurn / kPetals / 2, 55);

  pen.style(kStem, 2);
  pen.moveTo(at(64, 104));
  pen.curveTo(at(69, 134), at(63, 159));

  pen.style(kLeaf, 1);
  pen.leaf(at(65, 150), at(40, 152), at(40, 126), at(18, 126));
  pen.leaf(at(67, 142), at(92, 146), at(92, 120), at(112, 122));
}

}  // namespace

namespace scenes {

bool sunflower(Adafruit_GFX& gfx, uint32_t elapsedMs) {
  static uint32_t length = 0;
  return traceDrawing(gfx, elapsedMs, draw, length);
}

}  // namespace scenes
