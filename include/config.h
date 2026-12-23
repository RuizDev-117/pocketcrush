/**
 * @file config.h
 * @brief Pins, timings and display settings.
 */
#pragma once

#include <Arduino.h>

namespace config {

// Display (hardware SPI, write only)
constexpr int8_t kPinSclk = D8;   ///< GPIO19
constexpr int8_t kPinMosi = D10;  ///< GPIO18
constexpr int8_t kPinCs   = D3;   ///< GPIO21
constexpr int8_t kPinDc   = D2;   ///< GPIO2
constexpr int8_t kPinRst  = D1;   ///< GPIO1
constexpr uint32_t kSpiHz = 27000000;  ///< Lower to 16 MHz if long wires cause artifacts.
constexpr uint8_t kRotation = 0;       ///< Portrait 128x160. Use 2 to flip 180 degrees.

// Button (other leg to GND, internal pull-up)
constexpr uint8_t kPinButton = D0;            ///< GPIO0
constexpr uint32_t kDebounceSampleMs = 5;     ///< Sampling period while settling.
constexpr uint8_t kDebounceSamples = 10;      ///< Equal samples needed: 10 x 5 ms = 50 ms.
constexpr uint32_t kMinPressGapMs = 150;      ///< Presses closer than this to the last one are ignored.
constexpr uint8_t kPressQueueLength = 16;     ///< Validated presses waiting for the UI.

// Behaviour
constexpr uint8_t kPressesPerPhrase = 2;      ///< Presses needed to show the next phrase.
constexpr uint32_t kPressTimeoutMs = 3000;    ///< Max gap between presses; 0 = never expires.
constexpr uint32_t kPhraseDurationMs = 6000;  ///< Time a phrase stays on screen.

// Animations
constexpr uint32_t kFrameMs = 33;             ///< Frame period (about 30 fps).
constexpr uint32_t kTraceMs = 4000;           ///< Time to trace a whole flower.
constexpr uint32_t kEarthTurnMs = 6000;       ///< One full rotation of the Earth.
constexpr uint32_t kHeartTraceMs = 2500;      ///< Heart drawing time; erasing takes the same.
constexpr uint32_t kHeartHoldMs = 500;        ///< Pause with the heart complete.

}  // namespace config
