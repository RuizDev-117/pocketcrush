/**
 * @file trig.h
 * @brief Integer sine and cosine. The ESP32-C6 has no FPU.
 */
#pragma once

#include <stdint.h>

namespace trig {

constexpr int kTurn = 1024;     ///< Angle units per turn.
constexpr int32_t kOne = 16384; ///< Value returned for 1.0.

int32_t sine(int angle);
inline int32_t cosine(int angle) { return sine(angle + kTurn / 4); }

}  // namespace trig
