#include "core/game.h"
#include "config.h"
#include "core/entity_pool.h"
#include "raylib/raylib.h"
#include "raylib/raymath.h"
#include "ui/hud.h"
#include "ui/screens.h"
#include "world/boss.h"
#include "world/bullet.h"
#include "systems/collision.h"
#include "world/enemy.h"
#include "world/explosion.h"
#include "world/perk.h"
#include <string.h>

static const char* const HIGH_SCORE_FILE = "highscore.dat";

static void LoadWindowIcon()
{
    const char* path = TextFormat("%s%s", GetApplicationDirectory(), "assets/icon.png");
    Image icon = LoadImage(path);

    if (!IsImageValid(icon))
    {
        TraceLog(LOG_WARNING, "GAME: could not load window icon '%s'", path);
        return;
    }

    SetWindowIcon(icon);
    UnloadImage(icon);
}

static const char* HighScorePath()
{
    return TextFormat("%s%s", GetApplicationDirectory(), HIGH_SCORE_FILE);
}

static int LoadHighScore()
{
    const char* path = HighScorePath();
    int size = 0;
    unsigned char* data = LoadFileData(path, &size);
    if (data == nullptr) return 0;

    int value = 0;
    if (size == (int)sizeof(int))
    {
        memcpy(&value, data, sizeof(int));
    }
    UnloadFileData(data);

    if (size != (int)sizeof(int) || value < 0)
    {
        TraceLog(LOG_WARNING, "GAME: corrupted high score file '%s', ignored", path);
        return 0;
    }
    return value;
}

static void SaveHighScore(int highScore)
{
    const char* path = HighScorePath();
    if (!SaveFileData(path, &highScore, sizeof(int)))
    {
        TraceLog(LOG_WARNING, "GAME: could not save high score to '%s'", path);
    }
}

static void RemoveBoss(Game* game)
{
    BossDestroy(game->boss);
    game->boss = nullptr;
}

bool GameInit(Game* game)
{
    *game = (Game){ .state = STATE_SPLASH };

    LoadWindowIcon();

    if (!AtlasLoad(&game->atlas))
    {
        return false;
    }

    BitmapFontInit(&game->font, game->atlas.texture);

    game->playerBullets = EntityPoolCreate(PLAYER_BULLETS_CAPACITY, sizeof(Bullet));
    if (game->playerBullets == nullptr)
    {
        AtlasUnload(&game->atlas);
        return false;
    }

    game->enemyBullets = EntityPoolCreate(ENEMY_BULLETS_CAPACITY, sizeof(Bullet));
    if (game->enemyBullets == nullptr)
    {
        EntityPoolDestroy(game->playerBullets);
        AtlasUnload(&game->atlas);
        return false;
    }

    game->enemies = EntityPoolCreate(ENEMIES_CAPACITY, sizeof(Enemy));
    if (game->enemies == nullptr)
    {
        EntityPoolDestroy(game->enemyBullets);
        EntityPoolDestroy(game->playerBullets);
        AtlasUnload(&game->atlas);
        return false;
    }

    game->explosions = EntityPoolCreate(EXPLOSIONS_CAPACITY, sizeof(Explosion));
    if (game->explosions == nullptr)
    {
        EntityPoolDestroy(game->enemies);
        EntityPoolDestroy(game->enemyBullets);
        EntityPoolDestroy(game->playerBullets);
        AtlasUnload(&game->atlas);
        return false;
    }

    game->perks = EntityPoolCreate(PERKS_CAPACITY, sizeof(Perk));
    if (game->perks == nullptr)
    {
        EntityPoolDestroy(game->explosions);
        EntityPoolDestroy(game->enemies);
        EntityPoolDestroy(game->enemyBullets);
        EntityPoolDestroy(game->playerBullets);
        AtlasUnload(&game->atlas);
        return false;
    }

    const char* splashPath = TextFormat("%s%s", GetApplicationDirectory(), "assets/splash-screen.png");
    game->splashImage = LoadTexture(splashPath);
    if (!IsTextureValid(game->splashImage))
    {
        TraceLog(LOG_WARNING, "GAME: could not load splash image '%s'", splashPath);
    }

    GameAudioLoad(&game->audio);
    game->highScore = LoadHighScore();

    LevelInit(&game->level);
    PlayerInit(&game->player, &game->atlas);

    return true;
}

void GameDeinit(Game* game)
{
    if (game == nullptr) return;

    RemoveBoss(game);
    GameAudioUnload(&game->audio);
    if (IsTextureValid(game->splashImage))
    {
        UnloadTexture(game->splashImage);
    }
    EntityPoolDestroy(game->perks);
    EntityPoolDestroy(game->explosions);
    EntityPoolDestroy(game->enemies);
    EntityPoolDestroy(game->enemyBullets);
    EntityPoolDestroy(game->playerBullets);
    AtlasUnload(&game->atlas);

    *game = (Game){};
}

void GameChangeState(Game* game, GameState next)
{
    switch (next)
    {
        case STATE_MENU:
            game->menuIndex = 0;
            game->menuScreen = MENU_MAIN;
            GameAudioPlayMusic(&game->audio);
            break;

        case STATE_PLAYING:
            GameReset(game);
            GameAudioPlayMusic(&game->audio);
            break;

        case STATE_GAME_OVER:
            GameAudioStopMusic(&game->audio);
            if (game->score > game->highScore)
            {
                game->highScore = game->score;
                SaveHighScore(game->highScore);
            }
            break;

        case STATE_SPLASH:
            game->splashTimer = 0.0f;
            break;

        case STATE_COUNT:
            break;
    }

    game->state = next;
}

void GameReset(Game* game)
{
    game->score = 0;
    game->paused = false;
    RemoveBoss(game);
    game->bossExplosionsLeft = 0;
    game->bossExplosionTimer = 0.0f;
    EntityPoolClear(game->playerBullets);
    EntityPoolClear(game->enemyBullets);
    EntityPoolClear(game->enemies);
    EntityPoolClear(game->explosions);
    EntityPoolClear(game->perks);
    SpawnerInit(&game->spawner, SPAWNER_WAVES, SPAWNER_WAVE_COUNT);
    game->readyTimer = READY_DURATION;
    LevelInit(&game->level);
    PlayerInit(&game->player, &game->atlas);
}

void GamePause(Game* game)
{
    game->paused = true;
    game->pauseIndex = 0;
    GameAudioPauseMusic(&game->audio);
}

void GameResume(Game* game)
{
    game->paused = false;
    GameAudioResumeMusic(&game->audio);
}

bool GameShouldQuit(const Game *game)
{
    return game->quit;
}

#pragma region Update

static void AdvanceOnEnter(Game *game, GameState next)
{
    if (IsKeyPressed(KEY_ENTER))
    {
        GameChangeState(game, next);
    }
}

static void UpdateSplash(Game* game, float deltaTime)
{
    ScreensUpdateSplash(game, GetKeyPressed() != 0, deltaTime);
}

static void UpdateMenu(Game* game)
{
    int step = 0;
    if (IsKeyPressed(KEY_UP))
    {
        step -= 1;
    }
    if (IsKeyPressed(KEY_DOWN))
    {
        step += 1;
    }

    ScreensUpdateMenu(game, step, IsKeyPressed(KEY_ENTER), IsKeyPressed(KEY_ESCAPE));
}

static PlayerInput ReadPlayerInput()
{
    PlayerInput input = {};

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
    {
        input.dir.x -= 1.0f;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    {
        input.dir.x += 1.0f;
    }
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
    {
        input.dir.y -= 1.0f;
    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
    {
        input.dir.y += 1.0f;
    }

    input.fire = IsKeyDown(KEY_SPACE);

    return input;
}

static void FirePlayerBullets(Game* game)
{
    Vector2 muzzle = PlayerMuzzle(&game->player);
    Vector2 up = { 0.0f, -PLAYER_BULLET_SPEED };

    if (PlayerHasSpecial(&game->player))
    {
        for (int i = -1; i <= 1; i++)
        {
            BulletFire(game->playerBullets, muzzle, Vector2Rotate(up, i * BULLET_SPECIAL_ANGLE), BULLET_SPECIAL);
        }
        GameAudioPlaySfx(&game->audio, "shoot_special");
    }
    else if (BulletFire(game->playerBullets, muzzle, up, BULLET_NORMAL))
    {
        GameAudioPlaySfx(&game->audio, "shoot");
    }
}

static void SpawnBoss(Game* game)
{
    game->boss = BossCreate((int)(BOSS_MAX_HP * game->spawner.multiplier));
    if (game->boss == nullptr)
    {
        TraceLog(LOG_WARNING, "GAME: no boss this round, waves start again");
        SpawnerRestart(&game->spawner);
        return;
    }

    GameAudioPlayBossMusic(&game->audio);
}

static void KillBoss(Game* game)
{
    game->score += SCORE_BOSS;

    game->bossDeathPos = game->boss->pos;
    game->bossExplosionsLeft = BOSS_DEATH_EXPLOSIONS;
    game->bossExplosionTimer = 0.0f;

    RemoveBoss(game);
}

static void UpdateBossDeath(Game* game, float deltaTime)
{
    if (game->bossExplosionsLeft <= 0) return;

    game->bossExplosionTimer -= deltaTime;
    if (game->bossExplosionTimer > 0.0f) return;

    game->bossExplosionTimer = BOSS_DEATH_EXPLOSION_DELAY;
    game->bossExplosionsLeft--;

    Vector2 offset =
    {
        (float)GetRandomValue(-BOSS_DEATH_SPREAD, BOSS_DEATH_SPREAD),
        (float)GetRandomValue(-BOSS_DEATH_SPREAD, BOSS_DEATH_SPREAD),
    };
    ExplosionSpawn(game->explosions, Vector2Add(game->bossDeathPos, offset), EXPLOSION_BIG);
    GameAudioPlaySfx(&game->audio, "explosion_big");

    if (game->bossExplosionsLeft == 0)
    {
        SpawnerRestart(&game->spawner);
        GameAudioPlayMusic(&game->audio);
        game->readyTimer = READY_DURATION;
    }
}

static void UpdateBoss(Game* game, float deltaTime)
{
    if (game->boss == nullptr && game->spawner.finished && game->bossExplosionsLeft == 0)
    {
        SpawnBoss(game);
    }

    BossUpdate(game->boss, game->enemyBullets, &game->audio, deltaTime);
    UpdateBossDeath(game, deltaTime);
}

static void UpdatePaused(Game* game)
{
    int step = 0;
    if (IsKeyPressed(KEY_UP))
    {
        step -= 1;
    }
    if (IsKeyPressed(KEY_DOWN))
    {
        step += 1;
    }

    ScreensUpdatePause(game, step, IsKeyPressed(KEY_ENTER), IsKeyPressed(KEY_ESCAPE));
}

static void UpdatePlaying(Game* game, float deltaTime)
{
    if (game->paused)
    {
        UpdatePaused(game);
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        GamePause(game);
        return;
    }

    PlayerInput input = ReadPlayerInput();

    LevelUpdate(&game->level, deltaTime);
    if (PlayerUpdate(&game->player, &input, deltaTime))
    {
        FirePlayerBullets(game);
    }
    BulletsUpdate(game->playerBullets, deltaTime);
    if (game->readyTimer > 0.0f)
    {
        game->readyTimer -= deltaTime;
    }
    else
    {
        SpawnerUpdate(&game->spawner, deltaTime, game->enemies);
    }
    UpdateBoss(game, deltaTime);
    EnemiesUpdate(game->enemies, game->enemyBullets, game->player.pos, &game->audio, deltaTime);
    BulletsUpdate(game->enemyBullets, deltaTime);
    ExplosionsUpdate(game->explosions, deltaTime);
    PerksUpdate(game->perks, deltaTime);
    int energyBefore = game->player.energy;
    game->score += CollisionUpdate(&game->player, game->playerBullets, game->enemyBullets, game->enemies, game->explosions, game->perks, &game->audio);
    if (CollisionUpdateBoss(game->boss, &game->player, game->playerBullets, game->explosions, &game->audio))
    {
        KillBoss(game);
    }

    if (game->player.lostLife)
    {
        game->player.lostLife = false;
        ExplosionSpawn(game->explosions, game->player.pos, EXPLOSION_BIG);
        GameAudioPlaySfx(&game->audio, "explosion_big");
    }
    else if (game->player.energy < energyBefore)
    {
        GameAudioPlaySfx(&game->audio, "player_hit");
    }

    if (game->player.lives <= 0)
    {
        GameChangeState(game, STATE_GAME_OVER);
        return;
    }

    if (IsKeyPressed(KEY_F1))
    {
        game->showHitboxes = !game->showHitboxes;
    }
}

static void UpdateGameOver(Game* game)
{
    AdvanceOnEnter(game, STATE_MENU);
}

void GameUpdate(Game* game, float deltaTime)
{
    GameAudioUpdate(&game->audio);

    switch (game->state)
    {
        case STATE_SPLASH:
            UpdateSplash(game, deltaTime);
            break;

        case STATE_MENU:
            UpdateMenu(game);
            break;

        case STATE_PLAYING:
            UpdatePlaying(game, deltaTime);
            break;

        case STATE_GAME_OVER:
            UpdateGameOver(game);
            break;

        case STATE_COUNT: break;
    }
}

#pragma endregion

#pragma region Draw

static void DrawSplash(const Game* game)
{
    ScreensDrawSplash(game);
}

static void DrawMenu(const Game* game)
{
    ScreensDrawMenu(game);
}

static void DrawPlaying(const Game* game)
{
    if (game->paused)
    {
        ScreensDrawPause(game);
        return;
    }

    LevelDraw(&game->level, &game->atlas);
    EnemiesDraw(game->enemies, &game->atlas);
    BossDraw(game->boss, &game->atlas);
    PerksDraw(game->perks, &game->atlas);
    BulletsDraw(game->playerBullets, &game->atlas);
    BulletsDraw(game->enemyBullets, &game->atlas);
    PlayerDraw(&game->player, &game->atlas);
    ExplosionsDraw(game->explosions, &game->atlas);
    if (game->showHitboxes)
    {
        CollisionDrawHitboxes(&game->player, game->playerBullets, game->enemyBullets, game->enemies, game->perks, game->boss);
    }
    if (game->readyTimer > 0.0f)
    {
        if ((int)(game->readyTimer * READY_BLINK_RATE) % 2 == 0)
        {
            AtlasDraw(&game->atlas, SPRITE_TEXT_GET_READY_YELLOW, (Vector2){ SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f }, WHITE);
        }
    }

    HudDraw(game);
}

static void DrawGameOver(const Game* game)
{
    ScreensDrawGameOver(game);
}

void GameDraw(const Game* game)
{
    ClearBackground(BLACK);

    switch (game->state)
    {
        case STATE_SPLASH:
            DrawSplash(game);
            break;

        case STATE_MENU:
            DrawMenu(game);
            break;

        case STATE_PLAYING:
            DrawPlaying(game);
            break;

        case STATE_GAME_OVER:
            DrawGameOver(game);
            break;

        case STATE_COUNT: break;
    }
}

#pragma endregion