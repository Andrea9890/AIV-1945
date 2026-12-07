#pragma once

#include "core/game.h"

/**
 * @brief Goes to the menu after the splash time or on a key press
 * @param anyKey True if a key was pressed this frame
 * @param deltaTime Seconds since last frame
 */
void ScreensUpdateSplash(Game* game, bool anyKey, float deltaTime);

/**
 * @brief Draws the splash image fading in
 */
void ScreensDrawSplash(const Game* game);
