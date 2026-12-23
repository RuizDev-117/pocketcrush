/**
 * @file pen.h
 * @brief Pen that draws only a stretch of its path, used to animate strokes.
 *
 * A drawing is always described in full; the pen shows just the pixels whose
 * position along the path is inside [from, to).
 */
#pragma once

#include <Adafruit_GFX.h>

/// Point in 1/16 of a pixel.
struct Point {
  int16_t x;
  int16_t y;
};

/// Point from whole pixels.
constexpr Point at(int x, int y) {
  return {static_cast<int16_t>(x * 16), static_cast<int16_t>(y * 16)};
}

constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

class Pen {
 public:
  Pen(Adafruit_GFX& gfx, uint32_t from, uint32_t to);

  void style(uint16_t color, uint8_t width);
  void moveTo(Point p);
  void lineTo(Point p);
  /** @brief Quadratic curve from the current point. */
  void curveTo(Point ctrl, Point end);
  void dot(Point p);

  /**
   * @brief Closed shape made of two curves between a and b.
   *
   * Hides everything drawn after it, so draw the front first.
   */
  void petal(Point a, Point ctrl1, Point ctrl2, Point b);
  /** @brief Petal shape with a central vein. */
  void leaf(Point base, Point ctrl1, Point ctrl2, Point tip);
  /** @brief Hides everything drawn later inside a circle. */
  void coverCircle(Point center, int radius);

  /** @brief Visible pixels described so far. */
  uint32_t length() const { return position_; }

 private:
  void plot(int x, int y);

  Adafruit_GFX& gfx_;
  uint32_t from_;
  uint32_t to_;
  uint32_t position_ = 0;
  Point current_{0, 0};
  uint16_t color_ = 0xFFFF;
  uint8_t width_ = 1;
};

/**
 * @brief Traces a drawing progressively and leaves it complete.
 * @param total Cache for the path length; start it at 0.
 * @return true while the drawing is still in progress.
 */
bool traceDrawing(Adafruit_GFX& gfx, uint32_t elapsedMs, void (*draw)(Pen&), uint32_t& total);
