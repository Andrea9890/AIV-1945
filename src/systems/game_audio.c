#include "systems/game_audio.h"
#include "config.h"
#include "raylib/raylib.h"
#include <string.h>

typedef struct SfxInfo
{
    const char* name;
    const char* file;
} SfxInfo;

static const SfxInfo SFX_TABLE[] =
{
    { "explosion_small", "snd_explosion1.wav" },
    { "explosion_big",   "snd_explosion2.wav" },
    { "shoot",           "snd_shoot.wav" },
    { "shoot_special",   "snd_shoot_special.wav" },
    { "enemy_shoot",     "snd_enemy_shoot.wav" },
    { "player_hit",      "snd_player_hit.wav" },
    { "boss_hit",        "snd_boss_hit.wav" },
    { "perk_life",       "snd_perk_life.wav" },
    { "perk_special",    "snd_perk_special.wav" },
};

static constexpr int SFX_COUNT = sizeof(SFX_TABLE) / sizeof(SFX_TABLE[0]);
static const char* const MUSIC_FILE = "background.mp3";

static const char* AudioPath(const char* file)
{
    return TextFormat("%sassets/audio/%s", GetApplicationDirectory(), file);
}

void GameAudioLoad(GameAudio* audio)
{
    *audio = (GameAudio){};

    for (int i = 0; i < SFX_COUNT; i++)
    {
        const SfxInfo* info = &SFX_TABLE[i];
        if (info->file == nullptr) continue;

        audio->sounds[i] = LoadSound(AudioPath(info->file));
        if (!IsSoundValid(audio->sounds[i]))
        {
            TraceLog(LOG_WARNING, "AUDIO: could not load sound '%s'", info->file);
            continue;
        }

        SetSoundVolume(audio->sounds[i], SFX_VOLUME);
    }

    audio->music = LoadMusicStream(AudioPath(MUSIC_FILE));
    if (IsMusicValid(audio->music))
    {
        SetMusicVolume(audio->music, MUSIC_VOLUME);
        audio->hasMusic = true;
    }
    else
    {
        TraceLog(LOG_WARNING, "AUDIO: could not load music '%s'", MUSIC_FILE);
    }
}

void GameAudioUnload(GameAudio* audio)
{
    if (audio == nullptr) return;

    for (int i = 0; i < SFX_COUNT; i++)
    {
        if (IsSoundValid(audio->sounds[i]))
        {
            UnloadSound(audio->sounds[i]);
        }
    }

    if (audio->hasMusic)
    {
        UnloadMusicStream(audio->music);
        audio->hasMusic = false;
    }
}

void GameAudioPlaySfx(const GameAudio* audio, const char* name)
{
    if (audio == nullptr) return;

    for (int i = 0; i < SFX_COUNT; i++)
    {
        if (strcmp(SFX_TABLE[i].name, name) != 0) continue;

        if (IsSoundValid(audio->sounds[i]))
        {
            PlaySound(audio->sounds[i]);
        }
        return;
    }

    TraceLog(LOG_DEBUG, "AUDIO: no sound for '%s'", name);
}

void GameAudioPlayMusic(const GameAudio* audio)
{
    if (!audio->hasMusic) return;

    StopMusicStream(audio->music);
    SetMusicPitch(audio->music, 1.0f);
    PlayMusicStream(audio->music);
}

void GameAudioPlayBossMusic(const GameAudio* audio)
{
    if (!audio->hasMusic) return;

    StopMusicStream(audio->music);
    SetMusicPitch(audio->music, BOSS_MUSIC_PITCH);
    PlayMusicStream(audio->music);
}

void GameAudioStopMusic(const GameAudio* audio)
{
    if (!audio->hasMusic) return;

    StopMusicStream(audio->music);
}

void GameAudioPauseMusic(const GameAudio* audio)
{
    if (!audio->hasMusic) return;

    PauseMusicStream(audio->music);
}

void GameAudioResumeMusic(const GameAudio* audio)
{
    if (!audio->hasMusic) return;

    ResumeMusicStream(audio->music);
}

void GameAudioUpdate(const GameAudio* audio)
{
    if (!audio->hasMusic) return;

    UpdateMusicStream(audio->music);
}
