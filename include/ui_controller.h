/**
 * @file ui_controller.h
 * @brief Decides what is on screen. No hardware dependencies.
 */
#pragma once

#include <stdint.h>

class UiController {
 public:
  struct Settings {
    uint8_t pressesPerPhrase;
    uint32_t pressTimeoutMs;  ///< 0 = partial count never expires.
    uint32_t phraseDurationMs;
    unsigned phraseCount;
    unsigned sceneCount;
    uint32_t (*random)();  ///< Any uniform 32-bit source.
  };

  explicit UiController(const Settings& settings) : cfg_(settings), phrase_(settings.phraseCount) {}

  /**
   * @brief Registers one press.
   * @return true if a new phrase must be shown.
   */
  bool onPress(uint32_t nowMs) {
    if (cfg_.pressTimeoutMs != 0 && nowMs - lastPressMs_ > cfg_.pressTimeoutMs) {
      presses_ = 0;
    }
    lastPressMs_ = nowMs;
    if (++presses_ < cfg_.pressesPerPhrase) {
      return false;
    }
    presses_ = 0;
    pickPhrase();
    shownAtMs_ = nowMs;
    showingPhrase_ = true;
    return true;
  }

  /**
   * @brief Checks the phrase timeout and moves on to the next scene.
   * @return true if the scene must start.
   */
  bool onTick(uint32_t nowMs) {
    if (!showingPhrase_ || nowMs - shownAtMs_ < cfg_.phraseDurationMs) {
      return false;
    }
    showingPhrase_ = false;
    scene_ = (scene_ + 1) % cfg_.sceneCount;
    return true;
  }

  bool showingPhrase() const { return showingPhrase_; }
  unsigned phraseIndex() const { return phrase_; }
  unsigned sceneIndex() const { return scene_; }

 private:
  /// Random, never the same phrase twice in a row.
  void pickPhrase() {
    if (cfg_.phraseCount < 2) {
      phrase_ = 0;
    } else if (phrase_ >= cfg_.phraseCount) {
      phrase_ = cfg_.random() % cfg_.phraseCount;
    } else {
      phrase_ = (phrase_ + 1 + cfg_.random() % (cfg_.phraseCount - 1)) % cfg_.phraseCount;
    }
  }

  Settings cfg_;
  uint32_t lastPressMs_ = 0;
  uint32_t shownAtMs_ = 0;
  uint8_t presses_ = 0;
  unsigned phrase_;  ///< phraseCount until the first pick.
  unsigned scene_ = 0;
  bool showingPhrase_ = false;
};
