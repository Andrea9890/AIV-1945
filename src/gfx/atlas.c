#include "gfx/atlas.h"
#include <math.h>

static const char* const ATLAS_FILE     = "assets/1945_atlas.png";

static constexpr int ATLAS_GRID_START   = 4;
static constexpr int ATLAS_CELL_SIZE    = 32;
static constexpr int ATLAS_LINE_SIZE    = 1;
static constexpr int ATLAS_CELL_MARGIN  = 1;

#define ATLAS_CELL(x, y, w, h) {(x) + ATLAS_CELL_MARGIN, (y) + ATLAS_CELL_MARGIN, (w) - 2 * ATLAS_CELL_MARGIN, (h) - 2 * ATLAS_CELL_MARGIN}

#define ATLAS_GRID(col, row, cols, rows) ATLAS_CELL(ATLAS_GRID_START + (col) * (ATLAS_CELL_SIZE + ATLAS_LINE_SIZE), ATLAS_GRID_START + (row) * (ATLAS_CELL_SIZE + ATLAS_LINE_SIZE), (cols) * ATLAS_CELL_SIZE + ((cols) - 1) * ATLAS_LINE_SIZE, (rows) * ATLAS_CELL_SIZE + ((rows) - 1) * ATLAS_LINE_SIZE)

static const Rectangle SPRITE_FRAMES[] =
{
    [SPRITE_PLAYER_0]                   = ATLAS_GRID(0, 12, 2, 2),
    [SPRITE_PLAYER_1]                   = ATLAS_GRID(2, 12, 2, 2),
    [SPRITE_PLAYER_2]                   = ATLAS_GRID(4, 12, 2, 2),

    [SPRITE_ENEMY_GREEN_0]              = ATLAS_GRID(6, 14, 1, 1),
    [SPRITE_ENEMY_GREEN_1]              = ATLAS_GRID(7, 14, 1, 1),
    [SPRITE_ENEMY_GREEN_2]              = ATLAS_GRID(8, 14, 1, 1),

    [SPRITE_ENEMY_WHITE_0]              = ATLAS_GRID(3, 14, 1, 1),
    [SPRITE_ENEMY_WHITE_1]              = ATLAS_GRID(4, 14, 1, 1),
    [SPRITE_ENEMY_WHITE_2]              = ATLAS_GRID(5, 14, 1, 1),

    [SPRITE_ENEMY_BIG_0]                = ATLAS_GRID(8, 12, 2, 2),
    [SPRITE_ENEMY_BIG_1]                = ATLAS_GRID(10, 12, 2, 2),
    [SPRITE_ENEMY_BIG_2]                = ATLAS_GRID(12, 12, 2, 2),

    [SPRITE_BOSS_0]                     = ATLAS_GRID(18, 0, 3, 3),
    [SPRITE_BOSS_1]                     = ATLAS_GRID(21, 0, 3, 3),
    [SPRITE_BOSS_2]                     = ATLAS_GRID(24, 0, 3, 3),

    [SPRITE_PLAYER_BULLET]              = ATLAS_GRID(0, 5, 1, 1),
    [SPRITE_ENEMY_BULLET]               = ATLAS_GRID(1, 6, 1, 1),

    [SPRITE_SPECIAL_BULLET_0]           = ATLAS_GRID(1, 5, 1, 1),
    [SPRITE_SPECIAL_BULLET_1]           = ATLAS_GRID(1, 6, 1, 1),

    [SPRITE_POW_LIFE]                   = {238, 238, 28, 10},
    [SPRITE_POW_SP_BULLET]              = {237, 270, 29, 11},

    [SPRITE_EXPLOSION_SMALL_0]          = ATLAS_GRID(2, 5, 1, 1),
    [SPRITE_EXPLOSION_SMALL_1]          = ATLAS_GRID(3, 5, 1, 1),
    [SPRITE_EXPLOSION_SMALL_2]          = ATLAS_GRID(4, 5, 1, 1),
    [SPRITE_EXPLOSION_SMALL_3]          = ATLAS_GRID(5, 5, 1, 1),
    [SPRITE_EXPLOSION_SMALL_4]          = ATLAS_GRID(6, 5, 1, 1),
    [SPRITE_EXPLOSION_SMALL_5]          = ATLAS_GRID(7, 5, 1, 1),

    [SPRITE_EXPLOSION_BIG_0]            = ATLAS_GRID(0, 9, 2, 2),
    [SPRITE_EXPLOSION_BIG_1]            = ATLAS_GRID(2, 9, 2, 2),
    [SPRITE_EXPLOSION_BIG_2]            = ATLAS_GRID(4, 9, 2, 2),
    [SPRITE_EXPLOSION_BIG_3]            = ATLAS_GRID(6, 9, 2, 2),
    [SPRITE_EXPLOSION_BIG_4]            = ATLAS_GRID(8, 9, 2, 2),
    [SPRITE_EXPLOSION_BIG_5]            = ATLAS_GRID(10, 9, 2, 2),
    [SPRITE_EXPLOSION_BIG_6]            = ATLAS_GRID(12, 9, 2, 2),

    [SPRITE_ISLAND_0]                   = ATLAS_CELL(103, 499, 64, 65),
    [SPRITE_ISLAND_1]                   = ATLAS_CELL(168, 499, 64, 65),
    [SPRITE_ISLAND_2]                   = ATLAS_CELL(233, 499, 64, 65),

    [SPRITE_SEA]                        = ATLAS_GRID(8, 11, 1, 1),

    [SPRITE_ENERGY_BAR]                 = {372, 211, 130, 14},

    [SPRITE_TEXT_HIGH_SCORES_YELLOW]    = {574, 127, 114, 13},
    [SPRITE_TEXT_HIGH_SCORES_ORANGE]    = {574, 144, 114, 13},
    [SPRITE_TEXT_SCORE]                 = {574, 161, 60, 13},
    [SPRITE_TEXT_WAVE]                  = {574, 178, 52, 13},
    [SPRITE_TEXT_GAME_OVER_YELLOW]      = {303, 503, 97, 13},
    [SPRITE_TEXT_GAME_OVER_ORANGE]      = {303, 520, 97, 13},
    [SPRITE_TEXT_GET_READY_YELLOW]      = {303, 537, 98, 13},
    [SPRITE_TEXT_GET_READY_ORANGE]      = {303, 554, 98, 13},
    [SPRITE_TEXT_PLAY_GAME]             = {581, 390, 94, 13},
    [SPRITE_TEXT_OPTIONS]               = {581, 408, 74, 13},
    [SPRITE_TEXT_CREDITS]               = {581, 426, 73, 13},
    [SPRITE_TEXT_SCORING]               = {581, 444, 74, 13},
    [SPRITE_TEXT_QUIT]                  = {581, 462, 41, 14},
    [SPRITE_TEXT_MENU_ARROW]            = {570, 391, 6, 11},
};

static constexpr int FONT_ROW_COUNT = 2;

static const Rectangle FONT_ROW_AREAS[FONT_ROW_COUNT] =
{
    {580, 107, 102, 13},
    {416, 521, 310, 14},
};

static constexpr int ATLAS_BLACK_LIMIT = 12;

static void RemoveBlackBackground(Image* image, Rectangle area)
{
    Color* pixels = image->data;

    for (int y = (int)area.y; y < (int)(area.y + area.height); y++)
    {
        for (int x = (int)area.x; x < (int)(area.x + area.width); x++)
        {
            Color* pixel = &pixels[y * image->width + x];

            int brightness = pixel->r;
            if (pixel->g > brightness) brightness = pixel->g;
            if (pixel->b > brightness) brightness = pixel->b;

            // Black or almost black
            if (brightness <= ATLAS_BLACK_LIMIT)
            {
                *pixel = BLANK;
                continue;
            }

            pixel->r = pixel->r * 255 / brightness;
            pixel->g = pixel->g * 255 / brightness;
            pixel->b = pixel->b * 255 / brightness;

            // Brightness = opacity
            pixel->a = brightness;
        }
    }
}

bool AtlasLoad(Atlas* atlas)
{
    *atlas = (Atlas){};

    const char* path = TextFormat("%s%s", GetApplicationDirectory(), ATLAS_FILE);
    Image image = LoadImage(path);

    if (!IsImageValid(image))
    {
        TraceLog(LOG_ERROR, "ATLAS: could not load '%s'", path);
        return false;
    }

    ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

    for (int i = 0; i < FONT_ROW_COUNT; i++)
    {
        RemoveBlackBackground(&image, FONT_ROW_AREAS[i]);
    }

    for (int i = SPRITE_TEXT_HIGH_SCORES_YELLOW; i < SPRITE_COUNT; i++)
    {
        RemoveBlackBackground(&image, SPRITE_FRAMES[i]);
    }

    atlas->texture = LoadTextureFromImage(image);
    UnloadImage(image);

    if (!IsTextureValid(atlas->texture))
    {
        TraceLog(LOG_ERROR, "ATLAS: could not create the texture from '%s'", path);
        return false;
    }

    for (int i = 0; i < SPRITE_COUNT; i++)
    {
        atlas->frames[i] = SPRITE_FRAMES[i];

        if (atlas->frames[i].width <= 0 || atlas->frames[i].height <= 0)
        {
            TraceLog(LOG_WARNING, "ATLAS: sprite %d has no rectangle in SPRITE_FRAMES", i);
        }
    }

    return true;
}

void AtlasUnload(Atlas* atlas)
{
    if (atlas == nullptr) return;

    if (IsTextureValid(atlas->texture))
    {
        UnloadTexture(atlas->texture);
    }

    *atlas = (Atlas){};
}

void AtlasDraw(const Atlas* atlas, SpriteId id, Vector2 center, Color tint)
{
    Rectangle frame = atlas->frames[id];

    Vector2 topLeft =
    {
        floorf(center.x - frame.width * 0.5f),
        floorf(center.y - frame.height * 0.5f),
    };

    DrawTextureRec(atlas->texture, frame, topLeft, tint);
}

void AtlasDrawRotated(const Atlas* atlas, SpriteId id, Vector2 center, float rotation, Color tint)
{
    Rectangle frame = atlas->frames[id];

    Vector2 topLeft =
    {
        floorf(center.x - frame.width * 0.5f),
        floorf(center.y - frame.height * 0.5f),
    };
    Rectangle dest = { topLeft.x + frame.width * 0.5f, topLeft.y + frame.height * 0.5f, frame.width, frame.height };
    Vector2 origin = { frame.width * 0.5f, frame.height * 0.5f };

    DrawTexturePro(atlas->texture, frame, dest, origin, rotation, tint);
}