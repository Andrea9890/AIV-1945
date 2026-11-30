#pragma once

#include "gfx/atlas.h"

typedef struct Animation
{
    SpriteId first;
    int count;
    float frameTime;
    float timer;
    bool loop;
} Animation;

/**
 * @brief Creates an animation over consecutive sprites
 * @param first First sprite of the animation
 * @param count Number of frames
 * @param frameTime Seconds per frame
 * @param loop Restart when the last frame ends
 */
Animation AnimationInit(SpriteId first, int count, float frameTime, bool loop);

/**
 * @brief Advances the animation timer
 * @param deltaTime Seconds since last frame
 */
void AnimationUpdate(Animation* animation, float deltaTime);

/**
 * @brief Gets the sprite of the current frame
 */
SpriteId AnimationCurrentFrame(const Animation* animation);

/**
 * @brief Checks if a non-looping animation has ended
 * @return false if the animation loops
 */
bool AnimationIsFinished(const Animation* animation);

/**
 * @brief Restarts the animation from the first frame
 */
void AnimationReset(Animation* animation);
