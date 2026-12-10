#pragma once

#include "core/entity_pool.h"
#include "world/enemy.h"

typedef struct WaveDef
{
    float startTime;
    EnemyType type;
    EnemyBehavior behavior;
    int count;
    float interval;
    float x;
} WaveDef;

typedef struct Spawner
{
    const WaveDef* waves;
    int waveCount;
    float time;
    int waveIndex;
    int spawnedInWave;
    float nextSpawn;
    float multiplier;
    bool finished;
} Spawner;

extern const WaveDef SPAWNER_WAVES[];
extern const int SPAWNER_WAVE_COUNT;

/**
 * @brief Starts the spawner from the first wave of a table
 * @param waves Waves in order of startTime
 * @param waveCount Number of waves in the table
 */
void SpawnerInit(Spawner* spawner, const WaveDef* waves, int waveCount);

/**
 * @brief Restarts the waves again from the first one
 */
void SpawnerRestart(Spawner* spawner);

/**
 * @brief Updates the timer and spawns the enemies of the current wave
 * @param deltaTime Seconds since last frame
 * @param enemies Pool where the enemies are spawned
 */
void SpawnerUpdate(Spawner* spawner, float deltaTime, EntityPool* enemies);
