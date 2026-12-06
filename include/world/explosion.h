#pragma once

#include "core/entity_pool.h"
#include "gfx/animation.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"

typedef enum ExplosionSize
{
    EXPLOSION_SMALL,
    EXPLOSION_BIG,
} ExplosionSize;

typedef struct Explosion
{
    Vector2 pos;
    Animation anim;
} Explosion;

/**
 * @brief Takes an explosion from the pool and starts its animation
 * @param pos Position of the explosion center
 * @param size Size of the explosion
 * @return false if the pool is full
 */
bool ExplosionSpawn(EntityPool* pool, Vector2 pos, ExplosionSize size);

/**
 * @brief Update explosions and releases explosions whose animation has ended
 * @param deltaTime Seconds since last frame
 */
void ExplosionsUpdate(EntityPool* pool, float deltaTime);

/**
 * @brief Releases all the explosions in the pool
 */
void ExplosionsClear(EntityPool* pool);

/**
 * @brief Draws all the active explosions
 */
void ExplosionsDraw(const EntityPool* pool, const Atlas* atlas);
