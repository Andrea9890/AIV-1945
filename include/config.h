#pragma once

// Window
constexpr int SCREEN_WIDTH                  = 640;
constexpr int SCREEN_HEIGHT                 = 480;
constexpr int TARGET_FPS                    = 60;

// Player
constexpr float PLAYER_SPEED                = 250.0f;
constexpr float PLAYER_FRAME_TIME           = 0.05f;
constexpr float PLAYER_START_X              = SCREEN_WIDTH * 0.5f;
constexpr float PLAYER_START_Y              = SCREEN_HEIGHT - 80.0f;
constexpr float PLAYER_SHADOW_OFFSET_X      = 10.0f;
constexpr float PLAYER_SHADOW_OFFSET_Y      = 14.0f;
constexpr unsigned char PLAYER_SHADOW_ALPHA = 90;
constexpr int PLAYER_FRAME_COUNT            = 3;
constexpr int PLAYER_START_LIVES            = 3;
constexpr int PLAYER_MAX_ENERGY             = 100;

// Level
constexpr float LEVEL_SCROLL_SPEED          = 60.0f;
constexpr int LEVEL_MAX_ISLANDS             = 8;
constexpr int LEVEL_SEA_TILE_SIZE           = 30;
constexpr int LEVEL_ISLAND_RADIUS           = 45;
constexpr int LEVEL_RESPAWN_SPAN            = 400;
constexpr int LEVEL_PLACE_ATTEMPTS          = 16;
