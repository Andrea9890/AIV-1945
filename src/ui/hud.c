#include "ui/hud.h"
#include "config.h"
#include "raylib/raymath.h"

static void DrawScore(const Game* game)
{
    float labelWidth = game->atlas.frames[SPRITE_TEXT_SCORE].width;
    float labelHeight = game->atlas.frames[SPRITE_TEXT_SCORE].height;
    Vector2 center = { HUD_MARGIN + labelWidth * 0.5f, HUD_MARGIN + labelHeight * 0.5f };

    AtlasDraw(&game->atlas, SPRITE_TEXT_SCORE, center, WHITE);
    BitmapFontDrawNumber(&game->font, game->score, (Vector2){ HUD_MARGIN + labelWidth + HUD_LABEL_SPACING, HUD_MARGIN }, 1.0f, WHITE);
}

static void DrawWave(const Game* game)
{
    float labelWidth = game->atlas.frames[SPRITE_TEXT_WAVE].width;
    float labelHeight = game->atlas.frames[SPRITE_TEXT_WAVE].height;
    Vector2 center = { HUD_WAVE_X + labelWidth * 0.5f, HUD_MARGIN + labelHeight * 0.5f };

    AtlasDraw(&game->atlas, SPRITE_TEXT_WAVE, center, WHITE);
    BitmapFontDrawNumber(&game->font, game->spawner.waveIndex + 1, (Vector2){ HUD_WAVE_X + labelWidth + HUD_LABEL_SPACING, HUD_MARGIN }, 1.0f, WHITE);
}

static void DrawLives(const Game* game)
{
    Rectangle source = game->atlas.frames[SPRITE_PLAYER_0];
    float width = source.width * HUD_LIFE_ICON_SCALE;
    float height = source.height * HUD_LIFE_ICON_SCALE;

    for (int i = 0; i < game->player.lives; i++)
    {
        Rectangle dest =
        {
            HUD_MARGIN + i * (width + HUD_LIFE_ICON_SPACING),
            SCREEN_HEIGHT - HUD_MARGIN - height,
            width,
            height,
        };
        DrawTexturePro(game->atlas.texture, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    }
}

static void DrawEnergyBar(const Game* game)
{
    Rectangle frame = game->atlas.frames[SPRITE_ENERGY_BAR];
    Vector2 topLeft = { SCREEN_WIDTH - HUD_MARGIN - frame.width, SCREEN_HEIGHT - HUD_MARGIN - frame.height };

    float percent = (float)game->player.energy / PLAYER_MAX_ENERGY;
    percent = Clamp(percent, 0.0f, 1.0f);

    Color color = percent > HUD_ENERGY_LOW_PERCENT ? GREEN : RED;
    int fillWidth = (int)((frame.width - 2 * HUD_ENERGY_BORDER) * percent);

    DrawTextureRec(game->atlas.texture, frame, topLeft, WHITE);
    DrawRectangle((int)topLeft.x + HUD_ENERGY_BORDER, (int)topLeft.y + HUD_ENERGY_BORDER, fillWidth, (int)frame.height - 2 * HUD_ENERGY_BORDER, color);
}

void HudDraw(const Game* game)
{
    DrawScore(game);
    DrawWave(game);
    DrawLives(game);
    DrawEnergyBar(game);
}
