#pragma once

#include "config.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"

typedef struct Island
{
    SpriteId sprite;
    Vector2 pos;
    float rotation;
    bool active;
} Island;

typedef struct Level
{
    float scroll;
    float speed;
    Island islands[LEVEL_MAX_ISLANDS];
} Level;

/**
 * @brief Sets the level to its starting state
 */
void LevelInit(Level* level);

/**
 * @brief Scrolls the level
 * @param deltaTime Seconds since last frame
 */
void LevelUpdate(Level* level, float deltaTime);

/**
 * @brief Draws the sea and the islands
 */
void LevelDraw(const Level* level, const Atlas* atlas);
