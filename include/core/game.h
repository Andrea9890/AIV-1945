#pragma once

#include "core/entity_pool.h"
#include "gfx/atlas.h"
#include "gfx/bitmap_font.h"
#include "systems/game_audio.h"
#include "systems/spawner.h"
#include "world/boss.h"
#include "world/level.h"
#include "world/player.h"

typedef enum GameState
{
    STATE_SPLASH,
    STATE_MENU,
    STATE_PLAYING,
    STATE_GAME_OVER,
    STATE_COUNT
} GameState;

typedef enum MenuScreen
{
    MENU_MAIN,
    MENU_CONTROLS,
    MENU_CREDITS,
    MENU_SCORING
} MenuScreen;

typedef struct Game
{
    GameState state;
    MenuScreen menuScreen;
    Atlas atlas;
    Texture2D splashImage;
    BitmapFont font;
    GameAudio audio;
    Level level;
    Player player;
    EntityPool* playerBullets;
    EntityPool* enemyBullets;
    EntityPool* enemies;
    EntityPool* explosions;
    EntityPool* perks;
    Boss* boss;
    Spawner spawner;
    Vector2 bossDeathPos;
    int bossExplosionsLeft;
    float bossExplosionTimer;
    float readyTimer;
    int menuIndex;
    int pauseIndex;
    float splashTimer;
    int score;
    int highScore;
    bool paused;
    bool showHitboxes;
    bool quit;
} Game;

/**
 * @brief Initializes the game and loads its resources
 * @return false if initialization fails
 */
bool GameInit(Game* game);

/**
 * @brief Releases the game resources
 */
void GameDeinit(Game* game);

/**
 * @brief Updates the current game state
 * @param deltaTime Seconds since last frame
 */
void GameUpdate(Game* game, float deltaTime);

/**
 * @brief Draws the current game state
 */
void GameDraw(const Game* game);

/**
 * @brief Switches to another game state
 */
void GameChangeState(Game* game, GameState next);

/**
 * @brief Resets the game to the initial state
 */
void GameReset(Game* game);

/**
 * @brief Pauses the game and its music
 */
void GamePause(Game* game);

/**
 * @brief Resumes a paused game and its music
 */
void GameResume(Game* game);

/**
 * @brief Checks if the game should be quit
 */
bool GameShouldQuit(const Game* game);
