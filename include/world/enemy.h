#pragma once

#include "core/entity_pool.h"
#include "gfx/animation.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"

typedef enum EnemyType
{
    ENEMY_GREEN,
    ENEMY_WHITE,
    ENEMY_BIG,
    ENEMY_TYPE_COUNT
} EnemyType;

typedef enum EnemyBehavior
{
    ENEMY_STRAIGHT,
    ENEMY_DIAGONAL,
    ENEMY_ZIGZAG,
    ENEMY_STOP_AND_GO,
    ENEMY_BEHAVIOR_COUNT
} EnemyBehavior;

typedef struct EnemyStats
{
    SpriteId firstSprite;
    int hp;
    Vector2 hitboxSize;
} EnemyStats;

typedef struct Enemy
{
    Vector2 pos;
    Vector2 origin;
    Vector2 vel;
    EnemyType type;
    EnemyBehavior behavior;
    int hp;
    float timer;
    Animation sprite;
    Rectangle hitbox;
} Enemy;

/**
 * @brief Takes an enemy from the pool and places it on the screen
 * @param type Type of enemy
 * @param behavior Movement pattern
 * @param pos Starting position of the enemy center
 * @return false if the pool is full
 */
bool EnemySpawn(EntityPool* pool, EnemyType type, EnemyBehavior behavior, Vector2 pos);

/**
 * @brief Moves the enemies and releases the ones outside the screen
 * @param deltaTime Seconds since last frame
 */
void EnemiesUpdate(EntityPool* pool, float deltaTime);

/**
 * @brief Releases all the enemies in the pool
 */
void EnemiesClear(EntityPool* pool);

/**
 * @brief Draws all the active enemies
 */
void EnemiesDraw(const EntityPool* pool, const Atlas* atlas);
