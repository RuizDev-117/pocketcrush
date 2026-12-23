#include "button.h"

#include <driver/gpio.h>

#include "config.h"

namespace {

constexpr uint32_t kTaskStackBytes = 3072;
constexpr UBaseType_t kTaskPriority = 5;  // Above loop(): presses register while drawing.

QueueHandle_t s_queue = nullptr;
TaskHandle_t s_task = nullptr;

gpio_num_t buttonGpio() {
  return static_cast<gpio_num_t>(digitalPinToGPIONumber(config::kPinButton));
}

bool isPressed() { return digitalRead(config::kPinButton) == LOW; }

void ARDUINO_ISR_ATTR onEdge() {
  gpio_intr_disable(buttonGpio());
  BaseType_t woken = pdFALSE;
  vTaskNotifyGiveFromISR(s_task, &woken);
  portYIELD_FROM_ISR(woken);
}

bool readStableLevel() {
  bool level = isPressed();
  uint8_t equal = 0;
  while (equal < config::kDebounceSamples) {
    vTaskDelay(pdMS_TO_TICKS(config::kDebounceSampleMs));
    const bool now = isPressed();
    equal = (now == level) ? equal + 1 : 0;
    level = now;
  }
  return level;
}

void buttonTask(void*) {
  bool pressed = false;
  uint32_t lastPressMs = 0;
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    // Repeats if the level changed between the last sample and the unmask.
    do {
      const bool level = readStableLevel();
      if (level && !pressed) {
        const uint32_t now = millis();
        if (now - lastPressMs >= config::kMinPressGapMs) {
          lastPressMs = now;
          xQueueSend(s_queue, &now, 0);  // If full, the press is discarded.
        }
      }
      pressed = level;
      gpio_intr_enable(buttonGpio());
    } while (isPressed() != pressed);
  }
}

}  // namespace

namespace button {

bool begin() {
  pinMode(config::kPinButton, INPUT_PULLUP);

  s_queue = xQueueCreate(config::kPressQueueLength, sizeof(uint32_t));
  if (s_queue == nullptr) {
    return false;
  }
  if (xTaskCreate(buttonTask, "button", kTaskStackBytes, nullptr, kTaskPriority, &s_task) !=
      pdPASS) {
    return false;
  }
  attachInterrupt(digitalPinToInterrupt(config::kPinButton), onEdge, CHANGE);
  return true;
}

bool waitPress(uint32_t& pressedAtMs, TickType_t wait) {
  return xQueueReceive(s_queue, &pressedAtMs, wait) == pdTRUE;
}

}  // namespace button
