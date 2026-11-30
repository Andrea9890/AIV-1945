#pragma once

#include "gfx/animation.h"
#include "gfx/atlas.h"
#include "raylib/raylib.h"

typedef struct PlayerInput
{
    Vector2 dir;
    bool fire;
} PlayerInput;

typedef struct Player
{
    Vector2 pos;
    Vector2 velocity;
    Vector2 size;
    Animation sprite;

    // Combat
    int lives;
    int energy;
    float fireCooldown;
    float invulnerableTimer;
} Player;

void PlayerInit(Player* player, const Atlas* atlas);
void PlayerUpdate(Player* player, const PlayerInput* input, float deltaTime);
void PlayerDraw(const Player* player, const Atlas* atlas);
