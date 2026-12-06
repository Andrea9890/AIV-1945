#include "world/explosion.h"
#include "config.h"

static const SpriteId EXPLOSION_FIRST_SPRITES[] =
{
    [EXPLOSION_SMALL]   = SPRITE_EXPLOSION_SMALL_0,
    [EXPLOSION_BIG]     = SPRITE_EXPLOSION_BIG_0,
};

static const int EXPLOSION_FRAME_COUNTS[] =
{
    [EXPLOSION_SMALL]   = EXPLOSION_SMALL_FRAME_COUNT,
    [EXPLOSION_BIG]     = EXPLOSION_BIG_FRAME_COUNT,
};

bool ExplosionSpawn(EntityPool* pool, Vector2 pos, ExplosionSize size)
{
    Explosion* explosion = EntityPoolGet(pool);
    if (explosion == nullptr)
    {
        TraceLog(LOG_WARNING, "EXPLOSION: pool full, spawn skipped");
        return false;
    }

    explosion->pos = pos;
    explosion->anim = AnimationInit(EXPLOSION_FIRST_SPRITES[size], EXPLOSION_FRAME_COUNTS[size], EXPLOSION_FRAME_TIME, false);
    TraceLog(LOG_INFO, "EXPLOSION: spawn at (%.0f, %.0f), active %d/%d", pos.x, pos.y, EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
    return true;
}

void ExplosionsUpdate(EntityPool* pool, float deltaTime)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        Explosion* explosion = EntityPoolAt(pool, i);
        AnimationUpdate(&explosion->anim, deltaTime);

        if (AnimationIsFinished(&explosion->anim))
        {
            EntityPoolRelease(pool, explosion);
        }
    }
}

void ExplosionsClear(EntityPool* pool)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (EntityPoolIsActive(pool, i))
        {
            EntityPoolRelease(pool, EntityPoolAt(pool, i));
        }
    }
}

void ExplosionsDraw(const EntityPool* pool, const Atlas* atlas)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        const Explosion* explosion = AivArrayAt(&pool->items, (size_t)i);
        AtlasDraw(atlas, AnimationCurrentFrame(&explosion->anim), explosion->pos, WHITE);
    }
}
