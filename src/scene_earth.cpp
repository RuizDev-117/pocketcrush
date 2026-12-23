#include "coastline.h"
#include "config.h"
#include "pen.h"
#include "scenes.h"
#include "trig.h"

namespace {

constexpr uint16_t kOcean = rgb(40, 130, 255);
constexpr uint16_t kLand = rgb(70, 220, 90);
constexpr uint16_t kStar = rgb(255, 255, 255);
constexpr uint16_t kStarDim = rgb(110, 110, 140);

constexpr int kCenterX = 64;
constexpr int kCenterY = 80;
constexpr int kRadius = 54;
constexpr int kAxisTilt = 67;  // 23.4 degrees.
constexpr int kStars = 45;

/// Position on the unit sphere scaled to trig::kOne, z towards the viewer.
struct Vec {
  int32_t x;
  int32_t y;
  int32_t z;
};

Vec project(const CoastPoint& p, int rotation) {
  const int32_t cosLat = trig::cosine(p.lat);
  const int32_t x = cosLat * trig::sine(p.lon + rotation) / trig::kOne;
  const int32_t y = trig::sine(p.lat);
  const int32_t z = cosLat * trig::cosine(p.lon + rotation) / trig::kOne;
  const int32_t s = trig::sine(kAxisTilt);
  const int32_t c = trig::cosine(kAxisTilt);
  return {(x * c + y * s) / trig::kOne, (y * c - x * s) / trig::kOne, z};
}

/// Point where a segment crosses the visible edge of the globe.
Vec atHorizon(const Vec& a, const Vec& b) {
  const int32_t d = a.z - b.z;
  const auto mix = [&](int32_t p, int32_t q) {
    return p + static_cast<int32_t>(static_cast<int64_t>(q - p) * a.z / d);
  };
  return {mix(a.x, b.x), mix(a.y, b.y), 0};
}

int screenX(const Vec& v) { return kCenterX + (v.x * kRadius + trig::kOne / 2) / trig::kOne; }
int screenY(const Vec& v) { return kCenterY - (v.y * kRadius + trig::kOne / 2) / trig::kOne; }

void drawStars(Adafruit_GFX& gfx, uint32_t elapsedMs) {
  uint32_t seed = 2463534242u;
  const auto next = [&seed] {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
  };
  for (int i = 0; i < kStars; ++i) {
    const int x = next() % 128;
    const int y = next() % 160;
    const bool bright = ((elapsedMs / 400 + i) % 5) != 0 && i % 3 == 0;
    gfx.drawPixel(x, y, bright ? kStar : kStarDim);
  }
}

void drawCoast(Adafruit_GFX& gfx, int rotation) {
  bool penDown = false;
  Vec prev{0, 0, 0};
  for (const CoastPoint& p : kCoast) {
    if (p.lat == kCoastBreak) {
      penDown = false;
      continue;
    }
    const Vec cur = project(p, rotation);
    if (penDown && (prev.z > 0 || cur.z > 0)) {
      const Vec a = prev.z > 0 ? prev : atHorizon(prev, cur);
      const Vec b = cur.z > 0 ? cur : atHorizon(prev, cur);
      gfx.drawLine(screenX(a), screenY(a), screenX(b), screenY(b), kLand);
    }
    prev = cur;
    penDown = true;
  }
}

}  // namespace

namespace scenes {

bool earth(Adafruit_GFX& gfx, uint32_t elapsedMs) {
  // Growing angle: the surface moves west to east, as the real one does.
  const int rotation = (elapsedMs % config::kEarthTurnMs) * trig::kTurn / config::kEarthTurnMs;

  gfx.fillScreen(0);
  drawStars(gfx, elapsedMs);
  gfx.fillCircle(kCenterX, kCenterY, kRadius + 1, 0);
  drawCoast(gfx, rotation);
  gfx.drawCircle(kCenterX, kCenterY, kRadius + 1, kOcean);
  gfx.drawCircle(kCenterX, kCenterY, kRadius + 2, kOcean);
  return true;
}

}  // namespace scenes
