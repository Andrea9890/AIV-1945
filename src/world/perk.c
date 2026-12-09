#include "world/perk.h"
#include "config.h"

static const SpriteId PERK_SPRITES[] =
{
    [PERK_LIFE]             = SPRITE_POW_LIFE,
    [PERK_SPECIAL_BULLETS]  = SPRITE_POW_SP_BULLET,
};

static void UpdateHitbox(Perk* perk)
{
    perk->hitbox = (Rectangle)
    {
        perk->pos.x - PERK_HITBOX_WIDTH * 0.5f,
        perk->pos.y - PERK_HITBOX_HEIGHT * 0.5f,
        PERK_HITBOX_WIDTH,
        PERK_HITBOX_HEIGHT,
    };
}

bool PerkSpawn(EntityPool* pool, PerkType type, Vector2 pos)
{
    Perk* perk = EntityPoolGet(pool);
    if (perk == nullptr)
    {
        TraceLog(LOG_WARNING, "PERK: pool full, spawn skipped");
        return false;
    }

    perk->pos = pos;
    perk->type = type;
    UpdateHitbox(perk);
    TraceLog(LOG_INFO, "PERK: spawn %d at (%.0f, %.0f), active %d/%d", type, pos.x, pos.y, EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
    return true;
}

bool PerkTryDrop(EntityPool* pool, Vector2 pos)
{
    if (GetRandomValue(0, 99) >= PERK_DROP_PERCENT) return false;

    return PerkSpawn(pool, (PerkType)GetRandomValue(0, PERK_TYPE_COUNT - 1), pos);
}

void PerksUpdate(EntityPool* pool, float deltaTime)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        Perk* perk = EntityPoolAt(pool, i);
        perk->pos.y += PERK_FALL_SPEED * deltaTime;
        UpdateHitbox(perk);

        if (perk->pos.y > SCREEN_HEIGHT + PERK_OFFSCREEN_MARGIN)
        {
            EntityPoolRelease(pool, perk);
            TraceLog(LOG_INFO, "PERK: despawn, active %d/%d", EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
        }
    }
}

void PerkApply(const Perk* perk, Player* player)
{
    switch (perk->type)
    {
        case PERK_LIFE:
            if (player->lives < PLAYER_MAX_LIVES)
            {
                player->lives++;
            }
            break;

        case PERK_SPECIAL_BULLETS:
            player->specialTimer = PERK_SPECIAL_DURATION;
            break;

        case PERK_TYPE_COUNT:
            break;
    }
}

void PerksDraw(const EntityPool* pool, const Atlas* atlas)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        const Perk* perk = AivArrayAt(&pool->items, (size_t)i);
        AtlasDraw(atlas, PERK_SPRITES[perk->type], perk->pos, WHITE);
    }
}
