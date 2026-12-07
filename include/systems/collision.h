#pragma once

#include "core/entity_pool.h"
#include "raylib/raylib.h"
#include "systems/game_audio.h"
#include "world/player.h"

/**
 * @brief Create a smaller hitbox centered on the sprite
 * @param center Sprite center in world coordinates
 * @param frameRect Sprite rectangle in the atlas
 * @param shrink Hitbox shrink amount
 */
Rectangle HitboxFromSprite(Vector2 center, Rectangle frameRect, float shrink);

/**
 * @brief Checks if two rectangles overlap
 * @return true if overlapped, false otherwise
 */
bool CollisionCheck(Rectangle a, Rectangle b);

/**
 * @brief Checks the collisions between the player, the enemies and the bullets, applies their effects and spawns the explosions
 * @param enemyBullets Bullets fired by the enemies
 * @param explosions Pool where the explosions are spawned
 * @param audio Plays the explosion sounds
 * @return Score gained this frame
 */
int CollisionUpdate(Player* player, EntityPool* playerBullets, EntityPool* enemyBullets, EntityPool* enemies, EntityPool* explosions, const GameAudio* audio);

/**
 * @brief Draws the hitboxes of all the entities
 */
void CollisionDrawHitboxes(const Player* player, const EntityPool* playerBullets, const EntityPool* enemyBullets, const EntityPool* enemies);
