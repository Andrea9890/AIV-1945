#pragma once

#include "core/entity_pool.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"

typedef enum BulletType
{
    BULLET_NORMAL,
    BULLET_SPECIAL,
    BULLET_ENEMY,
} BulletType;

typedef struct Bullet
{
    Vector2 pos;
    Vector2 vel;
    BulletType type;
    Rectangle hitbox;
} Bullet;

/**
 * @brief Takes a bullet from the pool and fires it
 * @param pos Starting position of the bullet center
 * @param vel Velocity
 * @param type Type of bullet
 * @return false if the pool is full
 */
bool BulletFire(EntityPool* pool, Vector2 pos, Vector2 vel, BulletType type);

/**
 * @brief Moves the bullets and releases the ones outside the screen
 * @param deltaTime Seconds since last frame
 */
void BulletsUpdate(EntityPool* pool, float deltaTime);

/**
 * @brief Releases all the bullets in the pool
 */
void BulletsClear(EntityPool* pool);

/**
 * @brief Draws all the active bullets
 */
void BulletsDraw(const EntityPool* pool, const Atlas* atlas);
