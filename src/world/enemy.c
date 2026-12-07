#include "world/enemy.h"
#include "config.h"
#include "raylib/raymath.h"
#include "world/bullet.h"

static const EnemyStats ENEMY_STATS[] =
{
    [ENEMY_GREEN]   = { SPRITE_ENEMY_GREEN_0, 1, { 28.0f, 28.0f }, ENEMY_FIRE_STRAIGHT },
    [ENEMY_WHITE]   = { SPRITE_ENEMY_WHITE_0, 2, { 28.0f, 28.0f }, ENEMY_FIRE_AIMED },
    [ENEMY_BIG]     = { SPRITE_ENEMY_BIG_0, 6, { 60.0f, 60.0f }, ENEMY_FIRE_AIMED },
};

static float RandomFireDelay()
{
    float randomDelay = (float)GetRandomValue(0, 1000) / 1000.0f;
    return ENEMY_FIRE_DELAY_MIN + randomDelay * (ENEMY_FIRE_DELAY_MAX - ENEMY_FIRE_DELAY_MIN);
}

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

static bool IsOnScreen(const Enemy* enemy)
{
    return enemy->pos.x >= 0.0f && enemy->pos.x <= SCREEN_WIDTH
        && enemy->pos.y >= 0.0f && enemy->pos.y <= SCREEN_HEIGHT;
}

static void UpdateFire(Enemy* enemy, EntityPool* bullets, Vector2 target, const GameAudio* audio, float deltaTime)
{
    if (!IsOnScreen(enemy)) return;

    enemy->fireTimer -= deltaTime;
    if (enemy->fireTimer > 0.0f) return;

    enemy->fireTimer = RandomFireDelay();

    Vector2 dir = { 0.0f, 1.0f };
    if (ENEMY_STATS[enemy->type].fire == ENEMY_FIRE_AIMED)
    {
        dir = EnemyAimDirection(enemy->pos, target);
    }
    else if (enemy->behavior == ENEMY_DIAGONAL)
    {
        dir = Vector2Normalize(enemy->vel);
    }
    if (BulletFire(bullets, enemy->pos, Vector2Scale(dir, ENEMY_BULLET_SPEED), BULLET_ENEMY))
    {
        GameAudioPlaySfx(audio, "enemy_shoot");
    }
}

static void UpdateStraight(Enemy* enemy, float deltaTime)
{
    enemy->pos = Vector2Add(enemy->pos, Vector2Scale(enemy->vel, deltaTime));
}

static void UpdateDiagonal(Enemy* enemy)
{
    enemy->pos = Vector2Add(enemy->origin, Vector2Scale(enemy->vel, enemy->timer));
}

static void UpdateZigzag(Enemy* enemy)
{
    enemy->pos.y = enemy->origin.y + enemy->vel.y * enemy->timer;
    enemy->pos.x = enemy->origin.x + ENEMY_ZIGZAG_AMPLITUDE * sinf(2.0f * PI * ENEMY_ZIGZAG_FREQUENCY * enemy->timer);
}

static void UpdateStopAndGo(Enemy* enemy)
{
    // Seconds to reach the stop height
    float stopStart = fmaxf((ENEMY_STOP_Y - enemy->origin.y) / enemy->vel.y, 0.0f);
    float stopEnd = stopStart + ENEMY_STOP_TIME;

    // Going down
    if (enemy->timer < stopStart)
    {
        enemy->pos.y = enemy->origin.y + enemy->vel.y * enemy->timer;
    }
    else if (enemy->timer < stopEnd) // Standing still
    {
        enemy->pos.y = fmaxf(enemy->origin.y, ENEMY_STOP_Y);
    }
    else // Going down again
    {
        enemy->pos.y = fmaxf(enemy->origin.y, ENEMY_STOP_Y) + enemy->vel.y * (enemy->timer - stopEnd);
    }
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
    enemy->origin = pos;
    enemy->type = type;
    enemy->behavior = behavior;
    enemy->hp = ENEMY_STATS[type].hp;
    enemy->fireTimer = RandomFireDelay();
    enemy->sprite = AnimationInit(ENEMY_STATS[type].firstSprite, ENEMY_FRAME_COUNT, ENEMY_FRAME_TIME, true);

    switch (behavior)
    {
        case ENEMY_STRAIGHT:
            enemy->vel = (Vector2){ 0.0f, ENEMY_STRAIGHT_SPEED };
            break;
        case ENEMY_DIAGONAL:
            // Spawned left = right dir and spawned right = left dir
            enemy->vel = (Vector2){ pos.x < SCREEN_WIDTH * 0.5f ? ENEMY_DIAGONAL_SPEED_X : -ENEMY_DIAGONAL_SPEED_X, ENEMY_DIAGONAL_SPEED_Y };
            break;
        case ENEMY_ZIGZAG:
            enemy->vel = (Vector2){ 0.0f, ENEMY_ZIGZAG_SPEED };
            break;
        case ENEMY_STOP_AND_GO:
            enemy->vel = (Vector2){ 0.0f, ENEMY_STOP_SPEED };
            break;
        default:
            TraceLog(LOG_ERROR, "ENEMY: unknown behavior %d", enemy->behavior);
            break;
    }

    UpdateHitbox(enemy);
    TraceLog(LOG_INFO, "ENEMY: spawn at (%.0f, %.0f), active %d/%d", pos.x, pos.y, EntityPoolActiveCount(pool), EntityPoolCapacity(pool));
    return true;
}

Vector2 EnemyAimDirection(Vector2 from, Vector2 target)
{
    Vector2 diff = Vector2Subtract(target, from);
    if (Vector2LengthSqr(diff) < 0.0001f)
    {
        return (Vector2){ 0.0f, 1.0f };
    }
    return Vector2Normalize(diff);
}

void EnemiesUpdate(EntityPool* pool, EntityPool* bullets, Vector2 target, const GameAudio* audio, float deltaTime)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        Enemy* enemy = EntityPoolAt(pool, i);
        enemy->timer += deltaTime;

        switch (enemy->behavior)
        {
            case ENEMY_STRAIGHT:
                UpdateStraight(enemy, deltaTime);
                break;
            case ENEMY_DIAGONAL:
                UpdateDiagonal(enemy);
                break;
            case ENEMY_ZIGZAG:
                UpdateZigzag(enemy);
                break;
            case ENEMY_STOP_AND_GO:
                UpdateStopAndGo(enemy);
                break;
            default:
                TraceLog(LOG_ERROR, "ENEMY: unknown behavior %d", enemy->behavior);
                break;
        }

        UpdateFire(enemy, bullets, target, audio, deltaTime);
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
        Color shadowColor = { 0, 0, 0, ENEMY_SHADOW_ALPHA };

        float rotation = enemy->type == ENEMY_BIG ? 180.0f : 0.0f;

        if (enemy->behavior == ENEMY_DIAGONAL)
        {
            rotation -= atan2f(enemy->vel.x, enemy->vel.y) * RAD2DEG;
        }

        if (rotation != 0.0f)
        {
            AtlasDrawRotated(atlas, frame, shadowPos, rotation, shadowColor);
            AtlasDrawRotated(atlas, frame, enemy->pos, rotation, WHITE);
        }
        else
        {
            AtlasDraw(atlas, frame, shadowPos, shadowColor);
            AtlasDraw(atlas, frame, enemy->pos, WHITE);
        }
    }
}
