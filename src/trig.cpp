#include "trig.h"

#include <math.h>

namespace {

struct Table {
  int16_t value[trig::kTurn];
  Table() {
    for (int i = 0; i < trig::kTurn; ++i) {
      value[i] = lroundf(sinf(i * 6.2831853f / trig::kTurn) * trig::kOne);
    }
  }
};

}  // namespace

namespace trig {

int32_t sine(int angle) {
  static const Table table;
  return table.value[angle & (kTurn - 1)];
}

}  // namespace trig
