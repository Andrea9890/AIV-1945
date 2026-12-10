#include "systems/collision.h"
#include "config.h"
#include "world/bullet.h"
#include "world/enemy.h"
#include "world/explosion.h"
#include "world/perk.h"

static const int ENEMY_SCORES[] =
{
    [ENEMY_GREEN]   = SCORE_ENEMY_GREEN,
    [ENEMY_WHITE]   = SCORE_ENEMY_WHITE,
    [ENEMY_BIG]     = SCORE_ENEMY_BIG,
};

static const char* const PERK_SOUNDS[] =
{
    [PERK_LIFE]             = "perk_life",
    [PERK_SPECIAL_BULLETS]  = "perk_special",
};

static Rectangle PlayerHitbox(const Player* player)
{
    Rectangle frame = { 0.0f, 0.0f, player->size.x, player->size.y };
    return HitboxFromSprite(player->pos, frame, HITBOX_SHRINK);
}

static ExplosionSize EnemyExplosionSize(const Enemy* enemy)
{
    return enemy->type == ENEMY_BIG ? EXPLOSION_BIG : EXPLOSION_SMALL;
}

static const char* EnemyExplosionSound(const Enemy* enemy)
{
    return enemy->type == ENEMY_BIG ? "explosion_big" : "explosion_small";
}

static int PlayerBulletsHitEnemies(EntityPool* playerBullets, EntityPool* enemies, EntityPool* explosions, EntityPool* perks, const GameAudio* audio)
{
    int score = 0;

    for (int i = 0; i < EntityPoolCapacity(playerBullets); i++)
    {
        if (!EntityPoolIsActive(playerBullets, i)) continue;
        Bullet* bullet = EntityPoolAt(playerBullets, i);

        for (int j = 0; j < EntityPoolCapacity(enemies); j++)
        {
            if (!EntityPoolIsActive(enemies, j)) continue;
            Enemy* enemy = EntityPoolAt(enemies, j);

            if (!CollisionCheck(bullet->hitbox, enemy->hitbox)) continue;

            EntityPoolRelease(playerBullets, bullet);
            enemy->hp--;
            if (enemy->hp <= 0)
            {
                score += ENEMY_SCORES[enemy->type];
                ExplosionSpawn(explosions, enemy->pos, EnemyExplosionSize(enemy));
                GameAudioPlaySfx(audio, EnemyExplosionSound(enemy));
                PerkTryDrop(perks, enemy->pos);
                EntityPoolRelease(enemies, enemy);
            }

            break;
        }
    }
    return score;
}

static void PlayerBulletsHitEnemyBullets(EntityPool* playerBullets, EntityPool* enemyBullets, EntityPool* explosions)
{
    for (int i = 0; i < EntityPoolCapacity(enemyBullets); i++)
    {
        if (!EntityPoolIsActive(enemyBullets, i)) continue;
        Bullet* enemyBullet = EntityPoolAt(enemyBullets, i);

        for (int j = 0; j < EntityPoolCapacity(playerBullets); j++)
        {
            if (!EntityPoolIsActive(playerBullets, j)) continue;
            Bullet* playerBullet = EntityPoolAt(playerBullets, j);

            if (!CollisionCheck(enemyBullet->hitbox, playerBullet->hitbox)) continue;

            Vector2 middle = { (enemyBullet->pos.x + playerBullet->pos.x) * 0.5f, (enemyBullet->pos.y + playerBullet->pos.y) * 0.5f };
            ExplosionSpawn(explosions, middle, EXPLOSION_SMALL);
            EntityPoolRelease(enemyBullets, enemyBullet);
            EntityPoolRelease(playerBullets, playerBullet);
            break;
        }
    }
}

static void EnemiesHitPlayer(Player* player, EntityPool* enemies, EntityPool* explosions, const GameAudio* audio)
{
    Rectangle playerBox = PlayerHitbox(player);

    for (int i = 0; i < EntityPoolCapacity(enemies); i++)
    {
        if (PlayerIsInvulnerable(player)) return;

        if (!EntityPoolIsActive(enemies, i)) continue;
        Enemy* enemy = EntityPoolAt(enemies, i);

        if (!CollisionCheck(enemy->hitbox, playerBox)) continue;

        ExplosionSpawn(explosions, enemy->pos, EnemyExplosionSize(enemy));
        GameAudioPlaySfx(audio, EnemyExplosionSound(enemy));
        EntityPoolRelease(enemies, enemy);
        PlayerHit(player, ENEMY_CONTACT_DAMAGE);
    }
}

static void EnemyBulletsHitPlayer(Player* player, EntityPool* enemyBullets)
{
    Rectangle playerBox = PlayerHitbox(player);

    for (int i = 0; i < EntityPoolCapacity(enemyBullets); i++)
    {
        if (PlayerIsInvulnerable(player)) return;

        if (!EntityPoolIsActive(enemyBullets, i)) continue;
        Bullet* bullet = EntityPoolAt(enemyBullets, i);

        if (!CollisionCheck(bullet->hitbox, playerBox)) continue;

        EntityPoolRelease(enemyBullets, bullet);
        PlayerHit(player, ENEMY_BULLET_DAMAGE);
    }
}

static void PerksHitPlayer(Player* player, EntityPool* perks, const GameAudio* audio)
{
    Rectangle playerBox = PlayerHitbox(player);

    for (int i = 0; i < EntityPoolCapacity(perks); i++)
    {
        if (!EntityPoolIsActive(perks, i)) continue;
        Perk* perk = EntityPoolAt(perks, i);

        if (!CollisionCheck(perk->hitbox, playerBox)) continue;

        PerkApply(perk, player);
        GameAudioPlaySfx(audio, PERK_SOUNDS[perk->type]);
        EntityPoolRelease(perks, perk);
    }
}

static bool PlayerBulletsHitBoss(Boss* boss, EntityPool* playerBullets, EntityPool* explosions, const GameAudio* audio)
{
    for (int i = 0; i < EntityPoolCapacity(playerBullets); i++)
    {
        if (!EntityPoolIsActive(playerBullets, i)) continue;
        Bullet* bullet = EntityPoolAt(playerBullets, i);

        if (!CollisionCheck(bullet->hitbox, boss->hitbox)) continue;

        ExplosionSpawn(explosions, bullet->pos, EXPLOSION_SMALL);
        GameAudioPlaySfx(audio, "boss_hit");
        EntityPoolRelease(playerBullets, bullet);

        if (BossHit(boss, BOSS_BULLET_DAMAGE)) return true;
    }
    return false;
}

static void BossHitsPlayer(Boss* boss, Player* player)
{
    if (PlayerIsInvulnerable(player)) return;
    if (!CollisionCheck(boss->hitbox, PlayerHitbox(player))) return;

    PlayerHit(player, PLAYER_MAX_ENERGY);
}

Rectangle HitboxFromSprite(Vector2 center, Rectangle frameRect, float shrink)
{
    float width = frameRect.width * shrink;
    float height = frameRect.height * shrink;
    return (Rectangle){ center.x - width * 0.5f, center.y - height * 0.5f, width, height };
}

bool CollisionCheck(Rectangle a, Rectangle b)
{
    return CheckCollisionRecs(a, b);
}

int CollisionUpdate(Player* player, EntityPool* playerBullets, EntityPool* enemyBullets, EntityPool* enemies, EntityPool* explosions, EntityPool* perks, const GameAudio* audio)
{
    int score = PlayerBulletsHitEnemies(playerBullets, enemies, explosions, perks, audio);
    PlayerBulletsHitEnemyBullets(playerBullets, enemyBullets, explosions);
    EnemiesHitPlayer(player, enemies, explosions, audio);
    EnemyBulletsHitPlayer(player, enemyBullets);
    PerksHitPlayer(player, perks, audio);
    return score;
}

bool CollisionUpdateBoss(Boss* boss, Player* player, EntityPool* playerBullets, EntityPool* explosions, const GameAudio* audio)
{
    if (boss == nullptr) return false;

    bool killed = PlayerBulletsHitBoss(boss, playerBullets, explosions, audio);
    if (!killed)
    {
        BossHitsPlayer(boss, player);
    }
    return killed;
}

static void DrawBulletHitboxes(const EntityPool* pool, Color color)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        const Bullet* bullet = AivArrayAt(&pool->items, (size_t)i);
        DrawRectangleLinesEx(bullet->hitbox, 1.0f, color);
    }
}

static void DrawEnemyHitboxes(const EntityPool* pool, Color color)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        const Enemy* enemy = AivArrayAt(&pool->items, (size_t)i);
        DrawRectangleLinesEx(enemy->hitbox, 1.0f, color);
    }
}

static void DrawPerkHitboxes(const EntityPool* pool, Color color)
{
    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        if (!EntityPoolIsActive(pool, i)) continue;

        const Perk* perk = AivArrayAt(&pool->items, (size_t)i);
        DrawRectangleLinesEx(perk->hitbox, 1.0f, color);
    }
}

void CollisionDrawHitboxes(const Player* player, const EntityPool* playerBullets, const EntityPool* enemyBullets, const EntityPool* enemies, const EntityPool* perks, const Boss* boss)
{
    DrawBulletHitboxes(playerBullets, GREEN);
    DrawBulletHitboxes(enemyBullets, ORANGE);
    DrawEnemyHitboxes(enemies, RED);
    DrawPerkHitboxes(perks, YELLOW);
    DrawRectangleLinesEx(PlayerHitbox(player), 1.0f, SKYBLUE);

    if (boss != nullptr)
    {
        DrawRectangleLinesEx(boss->hitbox, 1.0f, MAGENTA);
    }
}
