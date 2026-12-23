#include "pen.h"

#include "config.h"

namespace {

constexpr int kSegments = 16;

GFXcanvas1& cover() {
  static GFXcanvas1 canvas(128, 160);
  return canvas;
}

int toPixel(int v) { return (v + 8) >> 4; }

Point curvePoint(Point a, Point ctrl, Point b, int i) {
  constexpr int kScale = kSegments * kSegments;
  const int u = kSegments - i;
  const auto mix = [&](int p, int c, int q) {
    return static_cast<int16_t>((u * u * p + 2 * u * i * c + i * i * q) / kScale);
  };
  return {mix(a.x, ctrl.x, b.x), mix(a.y, ctrl.y, b.y)};
}

}  // namespace

Pen::Pen(Adafruit_GFX& gfx, uint32_t from, uint32_t to) : gfx_(gfx), from_(from), to_(to) {
  cover().fillScreen(0);
}

void Pen::style(uint16_t color, uint8_t width) {
  color_ = color;
  width_ = width;
}

void Pen::plot(int x, int y) {
  if (cover().getPixel(x, y)) {
    return;
  }
  if (position_ >= from_ && position_ < to_) {
    for (int dy = 0; dy < width_; ++dy) {
      for (int dx = 0; dx < width_; ++dx) {
        if (!cover().getPixel(x + dx, y + dy)) {
          gfx_.drawPixel(x + dx, y + dy, color_);
        }
      }
    }
  }
  ++position_;
}

void Pen::moveTo(Point p) { current_ = p; }

void Pen::dot(Point p) {
  current_ = p;
  plot(toPixel(p.x), toPixel(p.y));
}

void Pen::lineTo(Point p) {
  int x = toPixel(current_.x);
  int y = toPixel(current_.y);
  const int x1 = toPixel(p.x);
  const int y1 = toPixel(p.y);
  const int dx = abs(x1 - x);
  const int dy = -abs(y1 - y);
  const int sx = x < x1 ? 1 : -1;
  const int sy = y < y1 ? 1 : -1;
  int err = dx + dy;
  while (x != x1 || y != y1) {
    const int e2 = 2 * err;
    if (e2 >= dy) {
      err += dy;
      x += sx;
    }
    if (e2 <= dx) {
      err += dx;
      y += sy;
    }
    plot(x, y);
  }
  current_ = p;
}

void Pen::curveTo(Point ctrl, Point end) {
  const Point start = current_;
  for (int i = 1; i <= kSegments; ++i) {
    lineTo(curvePoint(start, ctrl, end, i));
  }
}

void Pen::petal(Point a, Point ctrl1, Point ctrl2, Point b) {
  moveTo(a);
  curveTo(ctrl1, b);
  curveTo(ctrl2, a);

  Point p1 = a;
  Point p2 = a;
  for (int i = 1; i <= kSegments; ++i) {
    const Point q1 = curvePoint(a, ctrl1, b, i);
    const Point q2 = curvePoint(a, ctrl2, b, i);
    cover().fillTriangle(toPixel(p1.x), toPixel(p1.y), toPixel(p2.x), toPixel(p2.y),
                         toPixel(q1.x), toPixel(q1.y), 1);
    cover().fillTriangle(toPixel(p2.x), toPixel(p2.y), toPixel(q1.x), toPixel(q1.y),
                         toPixel(q2.x), toPixel(q2.y), 1);
    p1 = q1;
    p2 = q2;
  }
}

void Pen::leaf(Point base, Point ctrl1, Point ctrl2, Point tip) {
  moveTo(base);
  curveTo({static_cast<int16_t>((ctrl1.x + ctrl2.x) / 2),
           static_cast<int16_t>((ctrl1.y + ctrl2.y) / 2)},
          tip);
  petal(base, ctrl1, ctrl2, tip);
}

void Pen::coverCircle(Point center, int radius) {
  cover().fillCircle(toPixel(center.x), toPixel(center.y), radius, 1);
}

bool traceDrawing(Adafruit_GFX& gfx, uint32_t elapsedMs, void (*draw)(Pen&), uint32_t& total) {
  if (total == 0) {
    Pen ruler(gfx, 0, 0);
    draw(ruler);
    total = ruler.length();
  }
  const bool tracing = elapsedMs < config::kTraceMs;
  gfx.fillScreen(0);
  Pen pen(gfx, 0, tracing ? total * elapsedMs / config::kTraceMs : total);
  draw(pen);
  return tracing;
}
