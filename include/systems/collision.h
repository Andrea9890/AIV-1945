#pragma once

#include "core/entity_pool.h"
#include "raylib/raylib.h"
#include "systems/game_audio.h"
#include "world/boss.h"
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
 * @brief Checks the collisions between the player, the enemies, the bullets and the perks, applies their effects, spawns the explosions and the perks dropped by the killed enemies
 * @param enemyBullets Bullets fired by the enemies
 * @param explosions Pool where the explosions are spawned
 * @param perks Pool where the perks are dropped and picked up
 * @param audio Plays the explosion and perk sounds
 * @return Score gained this frame
 */
int CollisionUpdate(Player* player, EntityPool* playerBullets, EntityPool* enemyBullets, EntityPool* enemies, EntityPool* explosions, EntityPool* perks, const GameAudio* audio);

/**
 * @brief Checks the player bullets against the boss and the boss against the player
 * @param boss Boss to check
 * @param explosions Pool where the hit explosions are spawned
 * @param audio Plays the boss hit sound
 * @return true if the boss was killed this frame
 */
bool CollisionUpdateBoss(Boss* boss, Player* player, EntityPool* playerBullets, EntityPool* explosions, const GameAudio* audio);

/**
 * @brief Draws the hitboxes of all the entities
 * @param boss Boss hitbox
 */
void CollisionDrawHitboxes(const Player* player, const EntityPool* playerBullets, const EntityPool* enemyBullets, const EntityPool* enemies, const EntityPool* perks, const Boss* boss);
