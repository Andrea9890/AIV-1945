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
    float specialTimer;
    bool lostLife;
} Player;

/**
 * @brief Sets the player to its starting state
 */
void PlayerInit(Player* player, const Atlas* atlas);

/**
 * @brief Moves the player within the screen, animates it and handles the fire cooldown, invulnerability and special bullets timer
 * @param input Movement direction and fire button, ignored while invulnerable
 * @param deltaTime Seconds since last frame
 * @return true if the player fires this frame
 */
bool PlayerUpdate(Player* player, const PlayerInput* input, float deltaTime);

/**
 * @brief Removes energy from the player, ignored while invulnerable. When the energy reaches zero the player loses a life, gets full energy and becomes invulnerable
 * @param amount Energy points lost
 */
void PlayerHit(Player* player, int amount);

/**
 * @brief Checks if the player is invulnerable
 */
bool PlayerIsInvulnerable(const Player* player);

/**
 * @brief Checks if the special bullets are active
 */
bool PlayerHasSpecial(const Player* player);

/**
 * @brief Returns the position where the player's bullets start
 */
Vector2 PlayerMuzzle(const Player* player);

/**
 * @brief Draws the player, blinking while invulnerable
 */
void PlayerDraw(const Player* player, const Atlas* atlas);
