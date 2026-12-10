#include "systems/spawner.h"
#include "config.h"

static constexpr float LEFT_X   = -ENEMY_SPAWN_MARGIN;
static constexpr float RIGHT_X  = SCREEN_WIDTH + ENEMY_SPAWN_MARGIN;
static constexpr float CENTER_X = SCREEN_WIDTH * 0.5f;

const WaveDef SPAWNER_WAVES[] =
{
    {  2.0f, ENEMY_GREEN, ENEMY_STRAIGHT,    4, 0.6f, 160.0f },
    {  8.0f, ENEMY_GREEN, ENEMY_STRAIGHT,    4, 0.6f, 480.0f },
    { 14.0f, ENEMY_GREEN, ENEMY_DIAGONAL,    5, 0.7f, LEFT_X },
    { 21.0f, ENEMY_GREEN, ENEMY_DIAGONAL,    5, 0.7f, RIGHT_X },
    { 28.0f, ENEMY_GREEN, ENEMY_ZIGZAG,      5, 0.8f, CENTER_X },
    { 36.0f, ENEMY_WHITE, ENEMY_STOP_AND_GO, 3, 1.2f, 200.0f },
    { 44.0f, ENEMY_WHITE, ENEMY_ZIGZAG,      6, 0.7f, CENTER_X },
    { 53.0f, ENEMY_WHITE, ENEMY_DIAGONAL,    6, 0.6f, LEFT_X },
    { 62.0f, ENEMY_BIG,   ENEMY_STOP_AND_GO, 3, 2.5f, CENTER_X },
    { 75.0f, ENEMY_BIG,   ENEMY_STRAIGHT,    4, 1.0f, CENTER_X },
};

const int SPAWNER_WAVE_COUNT = sizeof(SPAWNER_WAVES) / sizeof(SPAWNER_WAVES[0]);

void SpawnerInit(Spawner* spawner, const WaveDef* waves, int waveCount)
{
    if (spawner == nullptr) return;

    spawner->waves = waves;
    spawner->waveCount = waveCount;
    spawner->time = 0.0f;
    spawner->waveIndex = 0;
    spawner->spawnedInWave = 0;
    spawner->nextSpawn = 0.0f;
    spawner->multiplier = 1.0f;
    spawner->finished = false;

    if (waves == nullptr || waveCount <= 0)
    {
        TraceLog(LOG_ERROR, "SPAWNER: empty wave table");
        spawner->finished = true;
        return;
    }

    spawner->nextSpawn = waves[0].startTime;
}

void SpawnerRestart(Spawner* spawner)
{
    if (spawner == nullptr) return;

    float multiplier = spawner->multiplier + SPAWNER_DIFFICULTY_STEP;
    SpawnerInit(spawner, spawner->waves, spawner->waveCount);
    spawner->multiplier = multiplier;
    TraceLog(LOG_INFO, "SPAWNER: waves restart, multiplier %.2f", multiplier);
}

void SpawnerUpdate(Spawner* spawner, float deltaTime, EntityPool* enemies)
{
    if (spawner == nullptr || spawner->finished) return;

    spawner->time += deltaTime * spawner->multiplier;

    const WaveDef* wave = &spawner->waves[spawner->waveIndex];

    while (spawner->spawnedInWave < wave->count && spawner->time >= spawner->nextSpawn)
    {
        Vector2 pos = { wave->x, -ENEMY_SPAWN_MARGIN };
        if (wave->behavior == ENEMY_DIAGONAL)
        {
            pos.y = SPAWNER_SIDE_Y;
        }

        EnemySpawn(enemies, wave->type, wave->behavior, pos);
        spawner->spawnedInWave++;
        spawner->nextSpawn += wave->interval;
    }

    if (spawner->spawnedInWave < wave->count) return;

    spawner->waveIndex++;
    spawner->spawnedInWave = 0;

    if (spawner->waveIndex >= spawner->waveCount)
    {
        spawner->finished = true;
        TraceLog(LOG_INFO, "SPAWNER: all waves done");
        return;
    }

    spawner->nextSpawn = spawner->waves[spawner->waveIndex].startTime;
}
