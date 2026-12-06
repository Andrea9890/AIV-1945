#include "core/game.h"
#include "config.h"
#include "core/entity_pool.h"
#include "raylib/raylib.h"
#include "world/bullet.h"
#include "systems/collision.h"
#include "world/enemy.h"
#include "world/explosion.h"

static const char* const STATE_NAMES[] = {
    [STATE_SPLASH]      = "SPLASH",
    [STATE_MENU]        = "MENU",
    [STATE_PLAYING]     = "PLAYING",
    [STATE_GAME_OVER]   = "GAME OVER",
};

static constexpr int STATE_NAME_FONT_SIZE   = 40;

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

    LevelInit(&game->level);
    PlayerInit(&game->player, &game->atlas);

    return true;
}

void GameDeinit(Game* game)
{
    if (game == nullptr) return;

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
            break;

        case STATE_PLAYING:
            game->score = 0;
            BulletsClear(game->playerBullets);
            BulletsClear(game->enemyBullets);
            EnemiesClear(game->enemies);
            ExplosionsClear(game->explosions);
            SpawnerInit(&game->spawner, SPAWNER_WAVES, SPAWNER_WAVE_COUNT);
            LevelInit(&game->level);
            PlayerInit(&game->player, &game->atlas);
            break;

        case STATE_GAME_OVER:
            if (game->score > game->highScore)
            {
                game->highScore = game->score;
            }
            break;

        case STATE_SPLASH:
        case STATE_COUNT:
            break;
    }

    game->state = next;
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
    AdvanceOnEnter(game, STATE_MENU);
}

static void UpdateMenu(Game* game, float deltaTime)
{
    AdvanceOnEnter(game, STATE_PLAYING);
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

static void UpdatePlaying(Game* game, float deltaTime)
{
    PlayerInput input = ReadPlayerInput();

    LevelUpdate(&game->level, deltaTime);
    if (PlayerUpdate(&game->player, &input, deltaTime))
    {
        Vector2 vel = { 0.0f, -PLAYER_BULLET_SPEED };
        BulletFire(game->playerBullets, PlayerMuzzle(&game->player), vel, BULLET_NORMAL);
    }
    BulletsUpdate(game->playerBullets, deltaTime);
    SpawnerUpdate(&game->spawner, deltaTime, game->enemies);
    EnemiesUpdate(game->enemies, game->enemyBullets, game->player.pos, deltaTime);
    BulletsUpdate(game->enemyBullets, deltaTime);
    ExplosionsUpdate(game->explosions, deltaTime);
    game->score += CollisionUpdate(&game->player, game->playerBullets, game->enemyBullets, game->enemies, game->explosions);

    if (game->player.lostLife)
    {
        game->player.lostLife = false;
        ExplosionSpawn(game->explosions, game->player.pos, EXPLOSION_BIG);
        TraceLog(LOG_INFO, "GAME: player lost a life, lives %d", game->player.lives);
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

    AdvanceOnEnter(game, STATE_GAME_OVER);
}

static void UpdateGameOver(Game* game, float deltaTime)
{
    AdvanceOnEnter(game, STATE_MENU);
}

void GameUpdate(Game* game, float deltaTime)
{
    switch (game->state)
    {
        case STATE_SPLASH:
            UpdateSplash(game, deltaTime);
            break;

        case STATE_MENU:
            UpdateMenu(game, deltaTime);
            break;

        case STATE_PLAYING:
            UpdatePlaying(game, deltaTime);
            break;

        case STATE_GAME_OVER:
            UpdateGameOver(game, deltaTime);
            break;

        case STATE_COUNT: break;
    }
}

#pragma endregion

#pragma region Draw

static void DrawStateName(GameState state)
{
    const char *name = STATE_NAMES[state];
    int width = MeasureText(name, STATE_NAME_FONT_SIZE);
    DrawText(name,(SCREEN_WIDTH - width) * 0.5f,(SCREEN_HEIGHT - STATE_NAME_FONT_SIZE) * 0.5f, STATE_NAME_FONT_SIZE, RAYWHITE);
}

static void DrawCenteredText(const Game* game, const char* text, float y, float scale, Color tint)
{
    Vector2 size = BitmapFontMeasure(&game->font, text, scale);
    BitmapFontDrawText(&game->font, text, (Vector2){ (SCREEN_WIDTH - size.x) * 0.5f, y }, scale, tint);
}

static void DrawSplash(const Game* game)
{
    DrawStateName(STATE_SPLASH);

    // Testing
    AtlasDraw(&game->atlas, SPRITE_TEXT_GET_READY_YELLOW, (Vector2){ SCREEN_WIDTH * 0.5f, 150.0f }, WHITE);
    AtlasDraw(&game->atlas, SPRITE_TEXT_GET_READY_ORANGE, (Vector2){ SCREEN_WIDTH * 0.5f, 175.0f }, WHITE);
    DrawCenteredText(game, "Press enter", 400.0f, 2.0f, WHITE);
}

static void DrawMenu(const Game* game)
{
    DrawStateName(STATE_MENU);

    // Testing
    static const SpriteId menu[] =
    {
        SPRITE_TEXT_PLAY_GAME, SPRITE_TEXT_OPTIONS, SPRITE_TEXT_SCORING, SPRITE_TEXT_QUIT,
    };

    AtlasDraw(&game->atlas, SPRITE_TEXT_HIGH_SCORES_YELLOW, (Vector2){ SCREEN_WIDTH * 0.5f, 100.0f }, WHITE);

    for (int i = 0; i < 4; i++)
    {
        Vector2 center = { SCREEN_WIDTH * 0.5f, 290.0f + i * 30.0f };
        AtlasDraw(&game->atlas, menu[i], center, WHITE);

        if (i == game->menuIndex)
        {
            Vector2 arrow = { center.x - game->atlas.frames[menu[i]].width * 0.5f - 14.0f, center.y };
            AtlasDraw(&game->atlas, SPRITE_TEXT_MENU_ARROW, arrow, WHITE);
        }
    }
}

static void DrawPlaying(const Game* game)
{
    LevelDraw(&game->level, &game->atlas);
    EnemiesDraw(game->enemies, &game->atlas);
    BulletsDraw(game->playerBullets, &game->atlas);
    BulletsDraw(game->enemyBullets, &game->atlas);
    PlayerDraw(&game->player, &game->atlas);
    ExplosionsDraw(game->explosions, &game->atlas);
    if (game->showHitboxes)
    {
        CollisionDrawHitboxes(&game->player, game->playerBullets, game->enemyBullets, game->enemies);
    }
    DrawStateName(STATE_PLAYING);

    // Testing
    float scoreWidth = game->atlas.frames[SPRITE_TEXT_SCORE].width;
    AtlasDraw(&game->atlas, SPRITE_TEXT_SCORE, (Vector2){ 10.0f + scoreWidth * 0.5f, 16.5f }, WHITE);
    BitmapFontDrawNumber(&game->font, game->score, (Vector2){ 10.0f + scoreWidth + 8.0f, 10.0f }, 1.0f, WHITE);

    float waveWidth = game->atlas.frames[SPRITE_TEXT_WAVE].width;
    AtlasDraw(&game->atlas, SPRITE_TEXT_WAVE, (Vector2){ 480.0f + waveWidth * 0.5f, 16.5f }, WHITE);
    BitmapFontDrawNumber(&game->font, game->spawner.waveIndex + 1, (Vector2){ 480.0f + waveWidth + 8.0f, 10.0f }, 1.0f, WHITE);

    const char* status = TextFormat("Lives %d  Energy %d", game->player.lives, game->player.energy);
    BitmapFontDrawText(&game->font, status, (Vector2){ 10.0f, SCREEN_HEIGHT - 24.0f }, 1.0f, YELLOW);
}

static void DrawGameOver(const Game* game)
{
    DrawStateName(STATE_GAME_OVER);

    // Testing
    AtlasDraw(&game->atlas, SPRITE_TEXT_GAME_OVER_YELLOW, (Vector2){ SCREEN_WIDTH * 0.5f, 150.0f }, WHITE);
    AtlasDraw(&game->atlas, SPRITE_TEXT_HIGH_SCORES_ORANGE, (Vector2){ SCREEN_WIDTH * 0.5f, 290.0f }, WHITE);
    DrawCenteredText(game, TextFormat("Score: %d", game->score), 320.0f, 2.0f, WHITE);
    DrawCenteredText(game, TextFormat("High score: %d", game->highScore), 350.0f, 2.0f, YELLOW);
    DrawCenteredText(game, "Press enter", 420.0f, 2.0f, WHITE);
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