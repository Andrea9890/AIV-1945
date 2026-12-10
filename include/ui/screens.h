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

/**
 * @brief Moves a menu index by a step wrapping around the ends
 * @param step Positive to go down, negative to go up
 * @param count Number of items
 */
int ScreensWrapIndex(int index, int step, int count);

/**
 * @brief Handles selection and confirm in the menu
 * @param step -1 up, 1 down
 * @param confirm True if enter was pressed this frame
 * @param back True if escape was pressed this frame
 */
void ScreensUpdateMenu(Game* game, int step, bool confirm, bool back);

/**
 * @brief Draws the current menu screen
 */
void ScreensDrawMenu(const Game* game);

/**
 * @brief Handles selection and confirm in the pause menu
 * @param step -1 up, 1 down
 * @param confirm True if enter was pressed this frame
 * @param back True if escape was pressed this frame
 */
void ScreensUpdatePause(Game* game, int step, bool confirm, bool back);

/**
 * @brief Draws the pause menu
 */
void ScreensDrawPause(const Game* game);

/**
 * @brief Draws the game over title with the final score and the high score
 */
void ScreensDrawGameOver(const Game* game);
