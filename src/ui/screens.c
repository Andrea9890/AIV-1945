#include "ui/screens.h"
#include "config.h"
#include "raylib/raylib.h"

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
