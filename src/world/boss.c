#include "world/boss.h"
#include "config.h"
#include "raylib/raymath.h"
#include "world/bullet.h"
#include <stdlib.h>

static const int BURST_SHOTS[] =
{
    [BOSS_PHASE_1]  = 4,
    [BOSS_PHASE_2]  = 1,
};

static const float BURST_PAUSES[] =
{
    [BOSS_PHASE_1]  = 1.2f,
    [BOSS_PHASE_2]  = 0.9f,
};

static void UpdateHitbox(Boss* boss)
{
    boss->hitbox = (Rectangle)
    {
        boss->pos.x - BOSS_HITBOX_WIDTH * 0.5f,
        boss->pos.y - BOSS_HITBOX_HEIGHT * 0.5f,
        BOSS_HITBOX_WIDTH,
        BOSS_HITBOX_HEIGHT,
    };
}

static void SetPhase(Boss* boss, BossPhase phase)
{
    boss->phase = phase;
    boss->shotsLeft = BURST_SHOTS[phase];
    boss->timer = BURST_PAUSES[phase];
    TraceLog(LOG_INFO, "BOSS: phase %d, hp %d/%d", phase, boss->hp, boss->maxHp);
}

static void UpdateEnter(Boss* boss, float deltaTime)
{
    boss->pos.y += BOSS_ENTER_SPEED * deltaTime;
    if (boss->pos.y < BOSS_STOP_Y) return;

    boss->pos.y = BOSS_STOP_Y;
    SetPhase(boss, BossPhaseFromHp(boss->hp, boss->maxHp));
}

static void UpdateMove(Boss* boss, float deltaTime)
{
    float speed = boss->phase == BOSS_PHASE_2 ? BOSS_FAST_SPEED : BOSS_SPEED;
    boss->pos.x += boss->direction * speed * deltaTime;

    if (boss->pos.x > SCREEN_WIDTH - BOSS_SIDE_MARGIN)
    {
        boss->pos.x = SCREEN_WIDTH - BOSS_SIDE_MARGIN;
        boss->direction = -1.0f;
    }
    else if (boss->pos.x < BOSS_SIDE_MARGIN)
    {
        boss->pos.x = BOSS_SIDE_MARGIN;
        boss->direction = 1.0f;
    }
}

static void FireStraight(EntityPool* bullets, Vector2 pos)
{
    Vector2 vel = { 0.0f, BOSS_BULLET_SPEED };
    BulletFire(bullets, (Vector2){ pos.x - BOSS_ENGINE_OFFSET_X, pos.y + BOSS_MUZZLE_OFFSET_Y }, vel, BULLET_ENEMY);
    BulletFire(bullets, (Vector2){ pos.x + BOSS_ENGINE_OFFSET_X, pos.y + BOSS_MUZZLE_OFFSET_Y }, vel, BULLET_ENEMY);
}

static void FireSpread(EntityPool* bullets, Vector2 muzzle)
{
    Vector2 down = { 0.0f, BOSS_BULLET_SPEED };

    for (int i = 0; i < BOSS_SPREAD_BULLETS; i++)
    {
        float angle = (i - (BOSS_SPREAD_BULLETS - 1) * 0.5f) * BOSS_SPREAD_ANGLE;
        BulletFire(bullets, muzzle, Vector2Rotate(down, angle), BULLET_ENEMY);
    }
}

static void UpdateFire(Boss* boss, EntityPool* bullets, const GameAudio* audio, float deltaTime)
{
    boss->timer -= deltaTime;
    if (boss->timer > 0.0f) return;

    if (boss->phase == BOSS_PHASE_1)
    {
        FireStraight(bullets, boss->pos);
    }
    else
    {
        FireSpread(bullets, (Vector2){ boss->pos.x, boss->pos.y + BOSS_MUZZLE_OFFSET_Y });
    }
    GameAudioPlaySfx(audio, "enemy_shoot");

    boss->shotsLeft--;
    if (boss->shotsLeft > 0)
    {
        boss->timer = BOSS_SHOT_DELAY;
        return;
    }

    boss->shotsLeft = BURST_SHOTS[boss->phase];
    boss->timer = BURST_PAUSES[boss->phase];
}

Boss* BossCreate(int maxHp)
{
    if (maxHp <= 0)
    {
        TraceLog(LOG_ERROR, "BOSS: invalid hp %d", maxHp);
        return nullptr;
    }

    Boss* boss = malloc(sizeof(Boss));
    if (boss == nullptr)
    {
        TraceLog(LOG_ERROR, "BOSS: allocation failed");
        return nullptr;
    }

    boss->pos = (Vector2){ SCREEN_WIDTH * 0.5f, BOSS_START_Y };
    boss->hp = maxHp;
    boss->maxHp = maxHp;
    boss->phase = BOSS_PHASE_ENTER;
    boss->timer = 0.0f;
    boss->shotsLeft = 0;
    boss->direction = 1.0f;
    boss->sprite = AnimationInit(SPRITE_BOSS_0, BOSS_FRAME_COUNT, BOSS_FRAME_TIME, true);
    UpdateHitbox(boss);

    TraceLog(LOG_INFO, "BOSS: created with %d hp", maxHp);
    return boss;
}

void BossDestroy(Boss* boss)
{
    if (boss == nullptr) return;

    TraceLog(LOG_INFO, "BOSS: destroyed");
    free(boss);
}

BossPhase BossPhaseFromHp(int hp, int maxHp)
{
    if (maxHp <= 0) return BOSS_PHASE_2;

    if (hp * 100 > maxHp * BOSS_PHASE_2_PERCENT) return BOSS_PHASE_1;
    return BOSS_PHASE_2;
}

void BossUpdate(Boss* boss, EntityPool* bullets, const GameAudio* audio, float deltaTime)
{
    if (boss == nullptr) return;

    AnimationUpdate(&boss->sprite, deltaTime);

    if (boss->phase == BOSS_PHASE_ENTER)
    {
        UpdateEnter(boss, deltaTime);
    }
    else
    {
        UpdateMove(boss, deltaTime);
        UpdateFire(boss, bullets, audio, deltaTime);
    }

    UpdateHitbox(boss);
}

bool BossHit(Boss* boss, int damage)
{
    if (boss == nullptr || boss->hp <= 0) return false;
    if (boss->phase == BOSS_PHASE_ENTER) return false;

    boss->hp -= damage;
    if (boss->hp < 0)
    {
        boss->hp = 0;
    }

    BossPhase phase = BossPhaseFromHp(boss->hp, boss->maxHp);
    if (phase != boss->phase)
    {
        SetPhase(boss, phase);
    }

    return boss->hp <= 0;
}

void BossDraw(const Boss* boss, const Atlas* atlas)
{
    if (boss == nullptr) return;

    SpriteId frame = AnimationCurrentFrame(&boss->sprite);
    Vector2 shadowPos = Vector2Add(boss->pos, (Vector2){ BOSS_SHADOW_OFFSET_X, BOSS_SHADOW_OFFSET_Y });
    Color shadowColor = { 0, 0, 0, BOSS_SHADOW_ALPHA };

    AtlasDrawRotated(atlas, frame, shadowPos, 180.0f, shadowColor);
    AtlasDrawRotated(atlas, frame, boss->pos, 180.0f, WHITE);
}
