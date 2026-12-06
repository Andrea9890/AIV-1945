#pragma once

#include "raylib/raylib.h"

constexpr int BITMAP_FONT_CHAR_COUNT = 39;

typedef struct BitmapFont
{
    Texture2D texture;
    Rectangle chars[BITMAP_FONT_CHAR_COUNT];
    float lineHeight;
} BitmapFont;

/**
 * @brief Initializes a bitmap font with a texture
 * @param texture Texture that holds the characters
 */
void BitmapFontInit(BitmapFont* font, Texture2D texture);

/**
 * @brief Gets the index of a character in the font table
 * @return -1 if the font has no image for the character
 */
int BitmapFontCharIndex(char c);

/**
 * @brief Draws a string from its top-left corner
 * @param pos Top-left corner of the text
 * @param scale Size multiplier
 * @param tint Color tint
 */
void BitmapFontDrawText(const BitmapFont* font, const char* text, Vector2 pos, float scale, Color tint);

/**
 * @brief Draws an integer number
 * @param pos Top-left corner of the number
 * @param scale Size multiplier
 * @param tint Color tint
 */
void BitmapFontDrawNumber(const BitmapFont* font, int value, Vector2 pos, float scale, Color tint);

/**
 * @brief Measures the size a string takes when drawn
 * @param scale Size multiplier
 * @return Width and height in pixels
 */
Vector2 BitmapFontMeasure(const BitmapFont* font, const char* text, float scale);
