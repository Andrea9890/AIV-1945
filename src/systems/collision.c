#include "systems/collision.h"
#include "config.h"
#include "world/bullet.h"
#include "world/enemy.h"

static const int ENEMY_SCORES[] =
{
    [ENEMY_GREEN]   = SCORE_ENEMY_GREEN,
    [ENEMY_WHITE]   = SCORE_ENEMY_WHITE,
    [ENEMY_BIG]     = SCORE_ENEMY_BIG,
};

static Rectangle PlayerHitbox(const Player* player)
{
    Rectangle frame = { 0.0f, 0.0f, player->size.x, player->size.y };
    return HitboxFromSprite(player->pos, frame, HITBOX_SHRINK);
}

static int PlayerBulletsHitEnemies(EntityPool* playerBullets, EntityPool* enemies)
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
                TraceLog(LOG_INFO, "COLLISION: explosion at (%.0f, %.0f)", enemy->pos.x, enemy->pos.y);
                // TODO: Add VFX
                EntityPoolRelease(enemies, enemy);
            }

            break;
        }
    }
    return score;
}

static void PlayerBulletsHitEnemyBullets(EntityPool* playerBullets, EntityPool* enemyBullets)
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
            TraceLog(LOG_INFO, "COLLISION: explosion at (%.0f, %.0f)", middle.x, middle.y);
            // TODO: Add VFX
            EntityPoolRelease(enemyBullets, enemyBullet);
            EntityPoolRelease(playerBullets, playerBullet);
            break;
        }
    }
}

static void EnemiesHitPlayer(Player* player, EntityPool* enemies)
{
    Rectangle playerBox = PlayerHitbox(player);

    for (int i = 0; i < EntityPoolCapacity(enemies); i++)
    {
        if (PlayerIsInvulnerable(player)) return;

        if (!EntityPoolIsActive(enemies, i)) continue;
        Enemy* enemy = EntityPoolAt(enemies, i);

        if (!CollisionCheck(enemy->hitbox, playerBox)) continue;

        TraceLog(LOG_INFO, "COLLISION: explosion at (%.0f, %.0f)", enemy->pos.x, enemy->pos.y);
        // TODO: Add VFX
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

int CollisionUpdate(Player* player, EntityPool* playerBullets, EntityPool* enemyBullets, EntityPool* enemies)
{
    int score = PlayerBulletsHitEnemies(playerBullets, enemies);
    PlayerBulletsHitEnemyBullets(playerBullets, enemyBullets);
    EnemiesHitPlayer(player, enemies);
    EnemyBulletsHitPlayer(player, enemyBullets);
    return score;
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

void CollisionDrawHitboxes(const Player* player, const EntityPool* playerBullets, const EntityPool* enemyBullets, const EntityPool* enemies)
{
    DrawBulletHitboxes(playerBullets, GREEN);
    DrawBulletHitboxes(enemyBullets, ORANGE);
    DrawEnemyHitboxes(enemies, RED);
    DrawRectangleLinesEx(PlayerHitbox(player), 1.0f, SKYBLUE);
}
