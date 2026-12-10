#pragma once

#include "core/entity_pool.h"
#include "gfx/animation.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"
#include "systems/game_audio.h"

typedef enum BossPhase
{
    BOSS_PHASE_ENTER,
    BOSS_PHASE_1,
    BOSS_PHASE_2,
} BossPhase;

typedef struct Boss
{
    Vector2 pos;
    int hp;
    int maxHp;
    BossPhase phase;
    float timer;
    int shotsLeft;
    float direction;
    Animation sprite;
    Rectangle hitbox;
} Boss;

/**
 * @brief Creates a boss
 * @param maxHp Starting hit points
 */
Boss* BossCreate(int maxHp);

/**
 * @brief Destroys the boss and frees its memory
 */
void BossDestroy(Boss* boss);

/**
 * @brief Gets the fight phase for the remaining hit points
 * @return BOSS_PHASE_1 above BOSS_PHASE_2_PERCENT, BOSS_PHASE_2 otherwise
 */
BossPhase BossPhaseFromHp(int hp, int maxHp);

/**
 * @brief Boss update logic
 * @param bullets Pool where the boss bullets are fired
 * @param audio Plays the shooting sound
 * @param deltaTime Seconds since last frame
 */
void BossUpdate(Boss* boss, EntityPool* bullets, const GameAudio* audio, float deltaTime);

/**
 * @brief Removes hit points and changes phase over a threshold
 * @param damage Hit points lost
 * @return true if boss hp <= 0
 */
bool BossHit(Boss* boss, int damage);

/**
 * @brief Draws the boss
 */
void BossDraw(const Boss* boss, const Atlas* atlas);
