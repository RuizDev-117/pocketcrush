/**
 * @file scenes.h
 * @brief Independent full-screen animations for a 128x160 portrait canvas.
 *
 * Each scene draws the frame for a given time and never blocks, so it can be
 * interrupted at any moment. To add one: write the function, declare it here
 * and append it to kScenes.
 */
#pragma once

#include <Adafruit_GFX.h>

namespace scenes {

/**
 * @brief Draws one frame.
 * @param elapsedMs Time since the scene started.
 * @return false once the picture is final and needs no more frames.
 */
using Scene = bool (*)(Adafruit_GFX& gfx, uint32_t elapsedMs);

bool tulip(Adafruit_GFX& gfx, uint32_t elapsedMs);
bool sunflower(Adafruit_GFX& gfx, uint32_t elapsedMs);
bool rose(Adafruit_GFX& gfx, uint32_t elapsedMs);
bool earth(Adafruit_GFX& gfx, uint32_t elapsedMs);
bool heart(Adafruit_GFX& gfx, uint32_t elapsedMs);

/// Order in which scenes appear, one after each phrase.
constexpr Scene kScenes[] = {tulip, sunflower, rose, earth, heart};
constexpr unsigned kSceneCount = sizeof(kScenes) / sizeof(kScenes[0]);

/**
 * @brief Centered phrase, word-wrapped at the largest text size that fits.
 * @param utf8 Text in UTF-8. '\n' forces a line break.
 */
void drawPhrase(Adafruit_GFX& gfx, const char* utf8);

}  // namespace scenes
