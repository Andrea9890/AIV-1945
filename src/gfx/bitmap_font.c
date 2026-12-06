#include "gfx/bitmap_font.h"
#include <math.h>

static constexpr int FONT_PUNCTUATION_START = 26;
static constexpr int FONT_DIGIT_START       = 29;

static constexpr float FONT_SPACE_WIDTH     = 8.0f;
static constexpr float FONT_LETTER_SPACING  = 1.0f;

static const Rectangle FONT_CHARS[BITMAP_FONT_CHAR_COUNT] =
{
    // 'A'-'Z'
    {416, 521, 11, 14}, {428, 521, 10, 14}, {439, 521, 10, 14}, {450, 521, 11, 14},
    {462, 521,  9, 14}, {472, 521, 10, 14}, {482, 521, 10, 14}, {494, 521, 12, 14},
    {507, 521,  6, 14}, {514, 521,  9, 14}, {524, 521, 12, 14}, {538, 521, 10, 14},
    {548, 521, 12, 14}, {561, 521, 11, 14}, {573, 521, 11, 14}, {585, 521, 10, 14},
    {596, 521, 11, 14}, {608, 521, 11, 14}, {620, 521,  9, 14}, {630, 521, 10, 14},
    {641, 521, 11, 14}, {653, 521, 10, 14}, {664, 521, 14, 14}, {678, 521, 11, 14},
    {689, 521, 11, 14}, {700, 521,  9, 14},

    // '.', '!', ':'
    {710, 521,  4, 14}, {716, 521,  4, 14}, {722, 521,  4, 14},

    // '0'-'9'
    {580, 107, 10, 13}, {593, 107,  5, 13}, {601, 107,  9, 13}, {611, 107,  9, 13},
    {621, 107,  9, 13}, {632, 107,  9, 13}, {642, 107,  9, 13}, {652, 107,  9, 13},
    {662, 107, 10, 13}, {672, 107, 10, 13},
};

static float FontAdvance(const BitmapFont* font, char c)
{
    if (c == ' ') return FONT_SPACE_WIDTH;

    int index = BitmapFontCharIndex(c);
    if (index < 0) return 0.0f;

    return font->chars[index].width + FONT_LETTER_SPACING;
}

void BitmapFontInit(BitmapFont* font, Texture2D texture)
{
    if (font == nullptr)
    {
        TraceLog(LOG_ERROR, "BITMAP_FONT: init with a null font");
        return;
    }

    font->texture = texture;
    font->lineHeight = 0.0f;

    for (int i = 0; i < BITMAP_FONT_CHAR_COUNT; i++)
    {
        font->chars[i] = FONT_CHARS[i];

        if (font->chars[i].height > font->lineHeight)
        {
            font->lineHeight = font->chars[i].height;
        }
    }
}

int BitmapFontCharIndex(char c)
{
    if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';

    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= '0' && c <= '9') return FONT_DIGIT_START + (c - '0');

    if (c == '.') return FONT_PUNCTUATION_START;
    if (c == '!') return FONT_PUNCTUATION_START + 1;
    if (c == ':') return FONT_PUNCTUATION_START + 2;

    return -1;
}

void BitmapFontDrawText(const BitmapFont* font, const char* text, Vector2 pos, float scale, Color tint)
{
    if (font == nullptr || text == nullptr)
    {
        TraceLog(LOG_ERROR, "BITMAP_FONT: draw with a null font or text");
        return;
    }

    float x = pos.x;

    for (const char* c = text; *c != '\0'; c++)
    {
        int index = BitmapFontCharIndex(*c);

        if (index >= 0)
        {
            Rectangle source = font->chars[index];
            Rectangle dest = { floorf(x), floorf(pos.y), source.width * scale, source.height * scale };
            DrawTexturePro(font->texture, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, tint);
        }

        x += FontAdvance(font, *c) * scale;
    }
}

void BitmapFontDrawNumber(const BitmapFont* font, int value, Vector2 pos, float scale, Color tint)
{
    BitmapFontDrawText(font, TextFormat("%d", value), pos, scale, tint);
}

Vector2 BitmapFontMeasure(const BitmapFont* font, const char* text, float scale)
{
    if (font == nullptr || text == nullptr)
    {
        TraceLog(LOG_ERROR, "BITMAP_FONT: measure with a null font or text");
        return (Vector2){ 0.0f, 0.0f };
    }

    float width = 0.0f;
    bool endsWithChar = false;

    for (const char* c = text; *c != '\0'; c++)
    {
        float advance = FontAdvance(font, *c);
        if (advance == 0.0f) continue;

        width += advance;
        endsWithChar = *c != ' ';
    }

    if (endsWithChar) width -= FONT_LETTER_SPACING;

    return (Vector2){ width * scale, font->lineHeight * scale };
}
