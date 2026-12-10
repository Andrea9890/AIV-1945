#pragma once

#include "config.h"
#include "raylib/raylib.h"

typedef struct GameAudio
{
    Sound sounds[AUDIO_MAX_SFX];
    Music music;
    bool hasMusic;
} GameAudio;

/**
 * @brief Loads the sound effects and the music
 */
void GameAudioLoad(GameAudio* audio);

/**
 * @brief Unloads all sounds and the music
 */
void GameAudioUnload(GameAudio* audio);

/**
 * @brief Plays the sound effect with the given name
 */
void GameAudioPlaySfx(const GameAudio* audio, const char* name);

/**
 * @brief Starts the music from the beginning
 */
void GameAudioPlayMusic(const GameAudio* audio);

/**
 * @brief Starts the music from the beginning with a higher pitch
 */
void GameAudioPlayBossMusic(const GameAudio* audio);

/**
 * @brief Stops the music
 */
void GameAudioStopMusic(const GameAudio* audio);

/**
 * @brief Pauses the music
 */
void GameAudioPauseMusic(const GameAudio* audio);

/**
 * @brief Resumes the music from where it was paused
 */
void GameAudioResumeMusic(const GameAudio* audio);

/**
 * @brief Updates the music stream
 */
void GameAudioUpdate(const GameAudio* audio);
