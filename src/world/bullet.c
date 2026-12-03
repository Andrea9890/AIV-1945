#include "world/bullet.h"
#include "config.h"
#include "raylib/raymath.h"

static const SpriteId BULLET_SPRITES[] =
{
    [BULLET_NORMAL]     = SPRITE_PLAYER_BULLET,
    [BULLET_SPECIAL]    = SPRITE_PLAYER_BULLET,
    [BULLET_ENEMY]      = SPRITE_ENEMY_BULLET,
};

static void UpdateHitbox(Bullet* bullet)
{
    bullet->hitbox = (Rectangle)
    {
        bullet->pos.x - BULLET_HITBOX_WIDTH * 0.5f,
        bullet->pos.y - BULLET_HITBOX_HEIGHT * 0.5f,
        BULLET_HITBOX_WIDTH,
        BULLET_HITBOX_HEIGHT,
    };
}

static bool IsOffScreen(const Bullet* bullet)
{
    return bullet->pos.x < -BULLET_OFFSCREEN_MARGIN
        || bullet->pos.x > SCREEN_WIDTH + BULLET_OFFSCREEN_MARGIN
        || bullet->pos.y < -BULLET_OFFSCREEN_MARGIN
        || bullet->pos.y > SCREEN_HEIGHT + BULLET_OFFSCREEN_MARGIN;
}

bool BulletFire(EntityPool* pool, Vector2 pos, Vector2 vel, BulletType type)
{
    Bullet* bullet = EntityPoolGet(pool);
    if (bullet == nullptr)
    {
        TraceLog(LOG_WARNING, "BULLET: pool full, shot skipped");
        return false;
    }

    bullet->pos = pos;
    bullet->vel = vel;
    bullet->type = type;
    UpdateHitbox(bullet);
    TraceLog(LOG_INFO, "BULLET: spawn at (%.0f, %.0f), active %d/%d", pos.x, pos.y, EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
    return true;
}

void BulletsUpdate(EntityPool* pool, float deltaTime)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        Bullet* bullet = EntityPoolAt(pool, i);
        bullet->pos = Vector2Add(bullet->pos, Vector2Scale(bullet->vel, deltaTime));
        UpdateHitbox(bullet);

        if (IsOffScreen(bullet))
        {
            EntityPoolRelease(pool, bullet);
            TraceLog(LOG_INFO, "BULLET: despawn at (%.0f, %.0f), active %d/%d", bullet->pos.x, bullet->pos.y, EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
        }
    }
}

void BulletsClear(EntityPool* pool)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (EntityPoolIsActive(pool, i))
        {
            EntityPoolRelease(pool, EntityPoolAt(pool, i));
        }
    }
}

void BulletsDraw(const EntityPool* pool, const Atlas* atlas)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        const Bullet* bullet = AivArrayAt(&pool->items, (size_t)i);
        AtlasDraw(atlas, BULLET_SPRITES[bullet->type], bullet->pos, WHITE);
    }
}
