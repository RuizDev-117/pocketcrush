/**
 * @file button.h
 * @brief Interrupt-driven, debounced push button with a bounded press queue.
 *
 * The ISR masks its own interrupt and wakes a task. The task waits for a stable
 * level, queues one event per real press and unmasks the interrupt. Contact
 * bounce therefore never reaches the queue.
 */
#pragma once

#include <Arduino.h>

namespace button {

/**
 * @brief Configures the pin, queue, task and interrupt. Call once.
 * @return false if any resource could not be created.
 */
bool begin();

/**
 * @brief Takes the oldest validated press.
 * @param[out] pressedAtMs millis() at the moment the press was validated.
 * @param wait Maximum time to block, in ticks.
 * @return true if a press was available.
 */
bool waitPress(uint32_t& pressedAtMs, TickType_t wait);

}  // namespace button
