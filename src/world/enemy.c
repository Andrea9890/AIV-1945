#include "world/enemy.h"
#include "config.h"
#include "raylib/raymath.h"

static const EnemyStats ENEMY_STATS[] =
{
    [ENEMY_GREEN]   = { SPRITE_ENEMY_GREEN_0, 1, { 28.0f, 28.0f } },
    [ENEMY_WHITE]   = { SPRITE_ENEMY_WHITE_0, 2, { 28.0f, 28.0f } },
    [ENEMY_BIG]     = { SPRITE_ENEMY_BIG_0, 6, { 60.0f, 60.0f } },
};

static void UpdateHitbox(Enemy* enemy)
{
    Vector2 size = ENEMY_STATS[enemy->type].hitboxSize;

    enemy->hitbox = (Rectangle)
    {
        enemy->pos.x - size.x * 0.5f,
        enemy->pos.y - size.y * 0.5f,
        size.x,
        size.y,
    };
}

static bool IsOffScreen(const Enemy* enemy)
{
    return enemy->pos.x < -ENEMY_OFFSCREEN_MARGIN
        || enemy->pos.x > SCREEN_WIDTH + ENEMY_OFFSCREEN_MARGIN
        || enemy->pos.y > SCREEN_HEIGHT + ENEMY_OFFSCREEN_MARGIN;
}

bool EnemySpawn(EntityPool* pool, EnemyType type, EnemyBehavior behavior, Vector2 pos)
{
    Enemy* enemy = EntityPoolGet(pool);
    if (enemy == nullptr)
    {
        TraceLog(LOG_WARNING, "ENEMY: pool full, spawn skipped");
        return false;
    }

    enemy->pos = pos;
    enemy->type = type;
    enemy->behavior = behavior;
    enemy->hp = ENEMY_STATS[type].hp;
    enemy->sprite = AnimationInit(ENEMY_STATS[type].firstSprite, ENEMY_FRAME_COUNT, ENEMY_FRAME_TIME, true);

    switch (behavior)
    {
        case ENEMY_STRAIGHT:
            enemy->vel = (Vector2){ 0.0f, ENEMY_STRAIGHT_SPEED };
            break;
    }

    UpdateHitbox(enemy);
    TraceLog(LOG_INFO, "ENEMY: spawn at (%.0f, %.0f), active %d/%d", pos.x, pos.y, EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
    return true;
}

void EnemiesUpdate(EntityPool* pool, float deltaTime)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        Enemy* enemy = EntityPoolAt(pool, i);
        enemy->timer += deltaTime;

        switch (enemy->behavior)
        {
            case ENEMY_STRAIGHT:
                enemy->pos = Vector2Add(enemy->pos, Vector2Scale(enemy->vel, deltaTime));
                break;
        }

        AnimationUpdate(&enemy->sprite, deltaTime);
        UpdateHitbox(enemy);

        if (IsOffScreen(enemy))
        {
            EntityPoolRelease(pool, enemy);
            TraceLog(LOG_INFO, "ENEMY: despawn at (%.0f, %.0f), active %d/%d", enemy->pos.x, enemy->pos.y, EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
        }
    }
}

void EnemiesClear(EntityPool* pool)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (EntityPoolIsActive(pool, i))
        {
            EntityPoolRelease(pool, EntityPoolAt(pool, i));
        }
    }
}

void EnemiesDraw(const EntityPool* pool, const Atlas* atlas)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        const Enemy* enemy = AivArrayAt(&pool->items, (size_t)i);
        SpriteId frame = AnimationCurrentFrame(&enemy->sprite);

        Vector2 shadowPos = Vector2Add(enemy->pos, (Vector2){ ENEMY_SHADOW_OFFSET_X, ENEMY_SHADOW_OFFSET_Y });
        AtlasDraw(atlas, frame, shadowPos, (Color){ 0, 0, 0, ENEMY_SHADOW_ALPHA });

        AtlasDraw(atlas, frame, enemy->pos, WHITE);
    }
}
