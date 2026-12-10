#pragma once

#include "raylib/raylib.h"

typedef enum SpriteId
{
    SPRITE_PLAYER_0,
    SPRITE_PLAYER_1,
    SPRITE_PLAYER_2,

    SPRITE_ENEMY_GREEN_0,
    SPRITE_ENEMY_GREEN_1,
    SPRITE_ENEMY_GREEN_2,

    SPRITE_ENEMY_WHITE_0,
    SPRITE_ENEMY_WHITE_1,
    SPRITE_ENEMY_WHITE_2,

    SPRITE_ENEMY_BIG_0,
    SPRITE_ENEMY_BIG_1,
    SPRITE_ENEMY_BIG_2,

    SPRITE_BOSS_0,
    SPRITE_BOSS_1,
    SPRITE_BOSS_2,

    SPRITE_PLAYER_BULLET,
    SPRITE_ENEMY_BULLET,

    SPRITE_SPECIAL_BULLET_0,
    SPRITE_SPECIAL_BULLET_1,

    SPRITE_POW_LIFE,
    SPRITE_POW_SP_BULLET,

    SPRITE_EXPLOSION_SMALL_0,
    SPRITE_EXPLOSION_SMALL_1,
    SPRITE_EXPLOSION_SMALL_2,
    SPRITE_EXPLOSION_SMALL_3,
    SPRITE_EXPLOSION_SMALL_4,
    SPRITE_EXPLOSION_SMALL_5,

    SPRITE_EXPLOSION_BIG_0,
    SPRITE_EXPLOSION_BIG_1,
    SPRITE_EXPLOSION_BIG_2,
    SPRITE_EXPLOSION_BIG_3,
    SPRITE_EXPLOSION_BIG_4,
    SPRITE_EXPLOSION_BIG_5,
    SPRITE_EXPLOSION_BIG_6,

    SPRITE_ISLAND_0,
    SPRITE_ISLAND_1,
    SPRITE_ISLAND_2,

    SPRITE_SEA,

    SPRITE_ENERGY_BAR,

    SPRITE_TEXT_HIGH_SCORES_YELLOW,
    SPRITE_TEXT_HIGH_SCORES_ORANGE,
    SPRITE_TEXT_SCORE,
    SPRITE_TEXT_WAVE,
    SPRITE_TEXT_GAME_OVER_YELLOW,
    SPRITE_TEXT_GAME_OVER_ORANGE,
    SPRITE_TEXT_GET_READY_YELLOW,
    SPRITE_TEXT_GET_READY_ORANGE,
    SPRITE_TEXT_PLAY_GAME,
    SPRITE_TEXT_OPTIONS,
    SPRITE_TEXT_CREDITS,
    SPRITE_TEXT_SCORING,
    SPRITE_TEXT_QUIT,
    SPRITE_TEXT_MENU_ARROW,

    SPRITE_COUNT
} SpriteId;

typedef struct Atlas
{
    Texture2D texture;
    Rectangle frames[SPRITE_COUNT];
} Atlas;

/**
 * @brief Loads the atlas texture and sprite rectangles
 * @return false if the texture cannot be loaded
 */
bool AtlasLoad(Atlas* atlas);

/**
 * @brief Unloads the atlas texture
 */
void AtlasUnload(Atlas* atlas);

/**
 * @brief Draws a sprite centered on a position
 * @param id Sprite to draw
 * @param center Position of the sprite center
 * @param tint Color tint
 */
void AtlasDraw(const Atlas* atlas, SpriteId id, Vector2 center, Color tint);

/**
 * @brief Draws a rotated sprite centered on a position
 * @param id Sprite to draw
 * @param center Position of the sprite center
 * @param rotation Rotation angle in degrees
 * @param tint Color tint
 */
void AtlasDrawRotated(const Atlas* atlas, SpriteId id, Vector2 center, float rotation, Color tint);
