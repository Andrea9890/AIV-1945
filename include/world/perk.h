#pragma once

#include "core/entity_pool.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"
#include "world/player.h"

typedef enum PerkType
{
    PERK_LIFE,
    PERK_SPECIAL_BULLETS,
    PERK_TYPE_COUNT
} PerkType;

typedef struct Perk
{
    Vector2 pos;
    PerkType type;
    Rectangle hitbox;
} Perk;

/**
 * @brief Takes a perk from the pool and places it on the screen
 * @param type Type of perk
 * @param pos Starting position of the perk center
 * @return false if the pool is full
 */
bool PerkSpawn(EntityPool* pool, PerkType type, Vector2 pos);

/**
 * @brief Spawns a perk of a random type
 * @param pos Starting position of the perk center
 * @return true if a perk was spawned
 */
bool PerkTryDrop(EntityPool* pool, Vector2 pos);

/**
 * @brief Moves the perks down and releases the ones outside the screen
 * @param deltaTime Seconds since last frame
 */
void PerksUpdate(EntityPool* pool, float deltaTime);

/**
 * @brief Applies the effect of a perk to the player
 */
void PerkApply(const Perk* perk, Player* player);

/**
 * @brief Draws all the active perks
 */
void PerksDraw(const EntityPool* pool, const Atlas* atlas);
