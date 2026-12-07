#pragma once

#include "core/entity_pool.h"
#include "gfx/animation.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"
#include "systems/game_audio.h"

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

typedef enum EnemyFire
{
    ENEMY_FIRE_STRAIGHT,
    ENEMY_FIRE_AIMED,
} EnemyFire;

typedef struct EnemyStats
{
    SpriteId firstSprite;
    int hp;
    Vector2 hitboxSize;
    EnemyFire fire;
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
    float fireTimer;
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
 * @brief Moves the enemies, fires their bullets and releases the enemies outside the screen
 * @param bullets Pool where the enemy bullets are fired
 * @param target Position the aimed shots point at
 * @param audio Plays the enemy shooting sound
 * @param deltaTime Seconds since last frame
 */
void EnemiesUpdate(EntityPool* pool, EntityPool* bullets, Vector2 target, const GameAudio* audio, float deltaTime);

/**
 * @brief Returns the normalized vector that points from one position to another
 * @return Normalized vector that points from one position to another
 */
Vector2 EnemyAimDirection(Vector2 from, Vector2 target);

/**
 * @brief Releases all the enemies in the pool
 */
void EnemiesClear(EntityPool* pool);

/**
 * @brief Draws all the active enemies
 */
void EnemiesDraw(const EntityPool* pool, const Atlas* atlas);
