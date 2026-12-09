#include "world/player.h"
#include "config.h"
#include "raylib/raymath.h"

static float ClampAxis(float value, float halfSize, float limit)
{
    return Clamp(value, halfSize, limit - halfSize);
}

void PlayerInit(Player* player, const Atlas* atlas)
{
    Rectangle frame = atlas->frames[SPRITE_PLAYER_0];

    *player = (Player)
    {
        .pos = { PLAYER_START_X, PLAYER_START_Y },
        .size = { frame.width, frame.height },
        .sprite = AnimationInit(SPRITE_PLAYER_0, PLAYER_FRAME_COUNT, PLAYER_FRAME_TIME, true),
        .lives = PLAYER_START_LIVES,
        .energy = PLAYER_MAX_ENERGY,
    };
}

static bool IsVisible(const Player* player)
{
    if (!PlayerIsInvulnerable(player)) return true;

    return (int)(player->invulnerableTimer * PLAYER_BLINK_RATE) % 2 == 0;
}

bool PlayerUpdate(Player* player, const PlayerInput* input, float deltaTime)
{
    if (player->invulnerableTimer > 0.0f)
    {
        player->invulnerableTimer -= deltaTime;
        if (player->invulnerableTimer < 0.0f)
        {
            player->invulnerableTimer = 0.0f;
        }
    }

    if (player->specialTimer > 0.0f)
    {
        player->specialTimer -= deltaTime;
        if (player->specialTimer < 0.0f)
        {
            player->specialTimer = 0.0f;
        }
    }

    PlayerInput noInput = {};
    if (PlayerIsInvulnerable(player))
    {
        input = &noInput;
    }

    Vector2 dir = Vector2Normalize(input->dir);

    player->velocity = Vector2Scale(dir, PLAYER_SPEED);
    player->pos = Vector2Add(player->pos, Vector2Scale(player->velocity, deltaTime));

    player->pos.x = ClampAxis(player->pos.x, player->size.x * 0.5f, SCREEN_WIDTH);
    player->pos.y = ClampAxis(player->pos.y, player->size.y * 0.5f, SCREEN_HEIGHT);

    AnimationUpdate(&player->sprite, deltaTime);

    player->fireCooldown = Clamp(player->fireCooldown - deltaTime, 0.0f, PLAYER_FIRE_COOLDOWN);
    if (input->fire && player->fireCooldown <= 0.0f)
    {
        player->fireCooldown = PLAYER_FIRE_COOLDOWN;
        return true;
    }
    return false;
}

void PlayerHit(Player* player, int amount)
{
    if (PlayerIsInvulnerable(player)) return;

    player->energy -= amount;
    if (player->energy <= 0)
    {
        player->lives--;
        player->energy = PLAYER_MAX_ENERGY;
        player->invulnerableTimer = PLAYER_INVULNERABLE_TIME;
        player->lostLife = true;
    }
}

bool PlayerIsInvulnerable(const Player* player)
{
    return player->invulnerableTimer > 0.0f;
}

bool PlayerHasSpecial(const Player* player)
{
    return player->specialTimer > 0.0f;
}

Vector2 PlayerMuzzle(const Player* player)
{
    return (Vector2){ player->pos.x, player->pos.y - player->size.y * 0.5f };
}

void PlayerDraw(const Player* player, const Atlas* atlas)
{
    if (!IsVisible(player)) return;

    SpriteId frame = AnimationCurrentFrame(&player->sprite);

    Vector2 shadowPos = Vector2Add(player->pos, (Vector2){ PLAYER_SHADOW_OFFSET_X, PLAYER_SHADOW_OFFSET_Y });
    AtlasDraw(atlas, frame, shadowPos, (Color){ 0, 0, 0, PLAYER_SHADOW_ALPHA });

    AtlasDraw(atlas, frame, player->pos, WHITE);
}
