#include "ui/screens.h"
#include "config.h"
#include "raylib/raylib.h"

enum MenuItem
{
    ITEM_PLAY,
    ITEM_CONTROLS,
    ITEM_CREDITS,
    ITEM_SCORING,
    ITEM_QUIT
};

enum PauseItem
{
    PAUSE_ITEM_CONTINUE,
    PAUSE_ITEM_QUIT
};

static const char* const CONTROLS_TEXT = "CONTROLS";

static const char* const PAUSE_LABELS[PAUSE_ITEM_COUNT] =
{
    [PAUSE_ITEM_CONTINUE] = "CONTINUE",
    [PAUSE_ITEM_QUIT]     = "QUIT TO MENU",
};

static const SpriteId MENU_SPRITES[MENU_ITEM_COUNT] =
{
    [ITEM_PLAY]     = SPRITE_TEXT_PLAY_GAME,
    [ITEM_CONTROLS] = SPRITE_COUNT,
    [ITEM_CREDITS]  = SPRITE_TEXT_CREDITS,
    [ITEM_SCORING]  = SPRITE_TEXT_SCORING,
    [ITEM_QUIT]     = SPRITE_TEXT_QUIT,
};

int ScreensWrapIndex(int index, int step, int count)
{
    return ((index + step) % count + count) % count;
}

static void SelectItem(Game* game)
{
    GameAudioPlaySfx(&game->audio, "perk_special");

    switch (game->menuIndex)
    {
        case ITEM_PLAY:
            GameChangeState(game, STATE_PLAYING);
            break;

        case ITEM_CONTROLS:
            game->menuScreen = MENU_CONTROLS;
            break;

        case ITEM_CREDITS:
            game->menuScreen = MENU_CREDITS;
            break;

        case ITEM_SCORING:
            game->menuScreen = MENU_SCORING;
            break;

        case ITEM_QUIT:
            game->quit = true;
            break;
    }
}

void ScreensUpdateMenu(Game* game, int step, bool confirm, bool back)
{
    if (game->menuScreen != MENU_MAIN)
    {
        if (back)
        {
            game->menuScreen = MENU_MAIN;
        }
        return;
    }

    if (step != 0)
    {
        game->menuIndex = ScreensWrapIndex(game->menuIndex, step, MENU_ITEM_COUNT);
        GameAudioPlaySfx(&game->audio, "shoot");
    }

    if (confirm)
    {
        SelectItem(game);
    }
}

static void DrawCenteredScaled(const Game* game, const char* text, float y, float scale, Color tint)
{
    Vector2 size = BitmapFontMeasure(&game->font, text, scale);
    BitmapFontDrawText(&game->font, text, (Vector2){ (SCREEN_WIDTH - size.x) * 0.5f, y }, scale, tint);
}

static void DrawCentered(const Game* game, const char* text, float y, Color tint)
{
    DrawCenteredScaled(game, text, y, MENU_TEXT_SCALE, tint);
}

static void DrawMenuArrow(const Game* game, Vector2 center, float width)
{
    Vector2 arrow = { center.x - width * 0.5f - MENU_ARROW_SPACING, center.y };
    AtlasDraw(&game->atlas, SPRITE_TEXT_MENU_ARROW, arrow, WHITE);
}

static void DrawMainMenu(const Game* game)
{
    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        SpriteId sprite = MENU_SPRITES[i];
        Vector2 center = { SCREEN_WIDTH * 0.5f, MENU_FIRST_Y + i * MENU_ITEM_SPACING };
        float width;

        if (sprite == SPRITE_COUNT)
        {
            Vector2 size = BitmapFontMeasure(&game->font, CONTROLS_TEXT, 1.0f);
            BitmapFontDrawText(&game->font, CONTROLS_TEXT, (Vector2){ center.x - size.x * 0.5f, center.y - size.y * 0.5f }, 1.0f, WHITE);
            width = size.x;
        }
        else
        {
            AtlasDraw(&game->atlas, sprite, center, WHITE);
            width = game->atlas.frames[sprite].width;
        }

        if (i == game->menuIndex)
        {
            DrawMenuArrow(game, center, width);
        }
    }
}

static void DrawControls(const Game* game)
{
    Vector2 size = BitmapFontMeasure(&game->font, CONTROLS_TEXT, 1.0f);
    BitmapFontDrawText(&game->font, CONTROLS_TEXT, (Vector2){ (SCREEN_WIDTH - size.x) * 0.5f, 100.0f - size.y * 0.5f }, 1.0f, WHITE);

    DrawCentered(game, "ARROWS OR WASD: MOVE", 200.0f, WHITE);
    DrawCentered(game, "SPACE: FIRE", 200.0f + MENU_TEXT_SPACING, WHITE);
    DrawCentered(game, "F1: HITBOXES", 200.0f + 2.0f * MENU_TEXT_SPACING, WHITE);
}

static void DrawCredits(const Game* game)
{
    AtlasDraw(&game->atlas, SPRITE_TEXT_CREDITS, (Vector2){ SCREEN_WIDTH * 0.5f, 100.0f }, WHITE);

    DrawCentered(game, "ANDREA BORCHIA", 200.0f, WHITE);
    DrawCentered(game, "AIV VGP3", 200.0f + MENU_TEXT_SPACING, WHITE);
    DrawCentered(game, "GRAPHICS BY ARI FELDMAN", 200.0f + 3.0f * MENU_TEXT_SPACING, WHITE);
}

static void DrawScoreRow(const Game* game, SpriteId sprite, int points, float y, float spriteX, float numberX)
{
    if (sprite == SPRITE_ENEMY_BIG_0)
    {
        AtlasDrawRotated(&game->atlas, sprite, (Vector2){ spriteX, y }, 180.0f, WHITE);
    }
    else
    {
        AtlasDraw(&game->atlas, sprite, (Vector2){ spriteX, y }, WHITE);
    }
    BitmapFontDrawNumber(&game->font, points, (Vector2){ numberX, y - game->font.lineHeight * 0.5f * MENU_TEXT_SCALE }, MENU_TEXT_SCALE, YELLOW);
}

static void DrawScoring(const Game* game)
{
    AtlasDraw(&game->atlas, SPRITE_TEXT_SCORING, (Vector2){ SCREEN_WIDTH * 0.5f, 100.0f }, WHITE);

    float spriteWidth = game->atlas.frames[SPRITE_ENEMY_BIG_0].width;
    float numberWidth = BitmapFontMeasure(&game->font, TextFormat("%d", SCORE_ENEMY_BIG), MENU_TEXT_SCALE).x;
    float left = (SCREEN_WIDTH - (spriteWidth + MENU_SCORE_SPACING + numberWidth)) * 0.5f;
    float spriteX = left + spriteWidth * 0.5f;
    float numberX = left + spriteWidth + MENU_SCORE_SPACING;

    DrawScoreRow(game, SPRITE_ENEMY_GREEN_0, SCORE_ENEMY_GREEN, 200.0f, spriteX, numberX);
    DrawScoreRow(game, SPRITE_ENEMY_WHITE_0, SCORE_ENEMY_WHITE, 260.0f, spriteX, numberX);
    DrawScoreRow(game, SPRITE_ENEMY_BIG_0, SCORE_ENEMY_BIG, 320.0f, spriteX, numberX);
}

void ScreensDrawMenu(const Game* game)
{
    switch (game->menuScreen)
    {
        case MENU_MAIN:
            DrawMainMenu(game);
            return;

        case MENU_CONTROLS:
            DrawControls(game);
            break;

        case MENU_CREDITS:
            DrawCredits(game);
            break;

        case MENU_SCORING:
            DrawScoring(game);
            break;
    }

    DrawCentered(game, "ESC: BACK", 420.0f, GRAY);
}

void ScreensUpdatePause(Game* game, int step, bool confirm, bool back)
{
    if (back)
    {
        GameResume(game);
        return;
    }

    if (step != 0)
    {
        game->pauseIndex = ScreensWrapIndex(game->pauseIndex, step, PAUSE_ITEM_COUNT);
        GameAudioPlaySfx(&game->audio, "shoot");
    }

    if (!confirm) return;

    GameAudioPlaySfx(&game->audio, "perk_special");

    if (game->pauseIndex == PAUSE_ITEM_CONTINUE)
    {
        GameResume(game);
    }
    else
    {
        GameReset(game);
        GameChangeState(game, STATE_MENU);
    }
}

void ScreensDrawPause(const Game* game)
{
    DrawCenteredScaled(game, "PAUSED", PAUSE_TITLE_Y, PAUSE_TITLE_SCALE, YELLOW);

    for (int i = 0; i < PAUSE_ITEM_COUNT; i++)
    {
        Vector2 size = BitmapFontMeasure(&game->font, PAUSE_LABELS[i], MENU_TEXT_SCALE);
        Vector2 center = { SCREEN_WIDTH * 0.5f, PAUSE_FIRST_Y + i * PAUSE_ITEM_SPACING };
        BitmapFontDrawText(&game->font, PAUSE_LABELS[i], (Vector2){ center.x - size.x * 0.5f, center.y - size.y * 0.5f }, MENU_TEXT_SCALE, WHITE);

        if (i == game->pauseIndex)
        {
            DrawMenuArrow(game, center, size.x);
        }
    }
}

void ScreensDrawGameOver(const Game* game)
{
    AtlasDraw(&game->atlas, SPRITE_TEXT_GAME_OVER_YELLOW, (Vector2){ SCREEN_WIDTH * 0.5f, GAME_OVER_TITLE_Y }, WHITE);

    DrawCenteredScaled(game, TextFormat("SCORE: %d", game->score), GAME_OVER_SCORE_Y, GAME_OVER_TEXT_SCALE, WHITE);
    DrawCenteredScaled(game, TextFormat("HIGH SCORE: %d", game->highScore), GAME_OVER_HIGH_SCORE_Y, GAME_OVER_TEXT_SCALE, YELLOW);
    DrawCentered(game, "PRESS ENTER TO GO BACK TO THE MENU", GAME_OVER_ENTER_Y, GRAY);
}

void ScreensUpdateSplash(Game* game, bool anyKey, float deltaTime)
{
    game->splashTimer += deltaTime;

    if (anyKey || game->splashTimer >= SPLASH_DURATION)
    {
        GameChangeState(game, STATE_MENU);
    }
}

void ScreensDrawSplash(const Game* game)
{
    float alpha = game->splashTimer / SPLASH_FADE_TIME;
    if (alpha > 1.0f)
    {
        alpha = 1.0f;
    }
    
    DrawTexture(game->splashImage, 0, 0, Fade(WHITE, alpha));
}
