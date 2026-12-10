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
constexpr int PLAYER_MAX_LIVES              = 5;
constexpr int PLAYER_MAX_ENERGY             = 100;
constexpr float PLAYER_FIRE_COOLDOWN        = 0.2f;
constexpr float PLAYER_BULLET_SPEED         = 500.0f;
constexpr float PLAYER_INVULNERABLE_TIME    = 3.0f;
constexpr float PLAYER_BLINK_RATE           = 10.0f;

// Bullets
constexpr int PLAYER_BULLETS_CAPACITY       = 32;
constexpr int ENEMY_BULLETS_CAPACITY        = 32;
constexpr float BULLET_HITBOX_WIDTH         = 8.0f;
constexpr float BULLET_HITBOX_HEIGHT        = 16.0f;
constexpr float BULLET_OFFSCREEN_MARGIN     = 16.0f;
constexpr float BULLET_SPECIAL_FRAME_TIME   = 0.08f;
constexpr float BULLET_SPECIAL_ANGLE        = 0.26f;

// Enemies
constexpr int ENEMIES_CAPACITY              = 16;
constexpr float ENEMY_FRAME_TIME            = 0.1f;
constexpr int ENEMY_FRAME_COUNT             = 3;
constexpr float ENEMY_STRAIGHT_SPEED        = 120.0f;
constexpr float ENEMY_DIAGONAL_SPEED_X      = 90.0f;
constexpr float ENEMY_DIAGONAL_SPEED_Y      = 90.0f;
constexpr float ENEMY_ZIGZAG_SPEED          = 100.0f;
constexpr float ENEMY_ZIGZAG_AMPLITUDE      = 80.0f;
constexpr float ENEMY_ZIGZAG_FREQUENCY      = 0.5f;
constexpr float ENEMY_STOP_SPEED            = 120.0f;
constexpr float ENEMY_STOP_Y                = 140.0f;
constexpr float ENEMY_STOP_TIME             = 2.0f;
constexpr float ENEMY_BULLET_SPEED          = 220.0f;
constexpr float ENEMY_FIRE_DELAY_MIN        = 1.0f;
constexpr float ENEMY_FIRE_DELAY_MAX        = 3.0f;
constexpr float ENEMY_OFFSCREEN_MARGIN      = 48.0f;
constexpr float ENEMY_SPAWN_MARGIN          = 32.0f;
constexpr float ENEMY_SHADOW_OFFSET_X       = 10.0f;
constexpr float ENEMY_SHADOW_OFFSET_Y       = 14.0f;
constexpr unsigned char ENEMY_SHADOW_ALPHA  = 90;

// Collision
constexpr float HITBOX_SHRINK               = 0.7f;
constexpr int ENEMY_BULLET_DAMAGE           = 10;
constexpr int ENEMY_CONTACT_DAMAGE          = 30;
constexpr int SCORE_ENEMY_GREEN             = 100;
constexpr int SCORE_ENEMY_WHITE             = 200;
constexpr int SCORE_ENEMY_BIG               = 500;

// Explosions
constexpr int EXPLOSIONS_CAPACITY           = 32;
constexpr float EXPLOSION_FRAME_TIME        = 0.06f;
constexpr int EXPLOSION_SMALL_FRAME_COUNT   = 6;
constexpr int EXPLOSION_BIG_FRAME_COUNT     = 7;

// Perks
constexpr int PERKS_CAPACITY                = 8;
constexpr int PERK_DROP_PERCENT             = 20;
constexpr float PERK_FALL_SPEED             = 50.0f;
constexpr float PERK_HITBOX_WIDTH           = 28.0f;
constexpr float PERK_HITBOX_HEIGHT          = 14.0f;
constexpr float PERK_OFFSCREEN_MARGIN       = 16.0f;
constexpr float PERK_SPECIAL_DURATION       = 8.0f;

// Boss
constexpr int BOSS_MAX_HP                   = 120;
constexpr float BOSS_FRAME_TIME             = 0.05f;
constexpr int BOSS_FRAME_COUNT              = 3;
constexpr float BOSS_START_Y                = -60.0f;
constexpr float BOSS_STOP_Y                 = 110.0f;
constexpr float BOSS_ENTER_SPEED            = 60.0f;
constexpr float BOSS_SPEED                  = 70.0f;
constexpr float BOSS_FAST_SPEED             = 120.0f;
constexpr float BOSS_SIDE_MARGIN            = 60.0f;
constexpr int BOSS_PHASE_2_PERCENT          = 50;
constexpr float BOSS_BULLET_SPEED           = 200.0f;
constexpr float BOSS_SHOT_DELAY             = 0.15f;
constexpr float BOSS_ENGINE_OFFSET_X        = 22.0f;
constexpr float BOSS_MUZZLE_OFFSET_Y        = 36.0f;
constexpr int BOSS_SPREAD_BULLETS           = 5;
constexpr float BOSS_SPREAD_ANGLE           = 0.3f;
constexpr float BOSS_HITBOX_WIDTH           = 76.0f;
constexpr float BOSS_HITBOX_HEIGHT          = 56.0f;
constexpr float BOSS_SHADOW_OFFSET_X        = 16.0f;
constexpr float BOSS_SHADOW_OFFSET_Y        = 22.0f;
constexpr unsigned char BOSS_SHADOW_ALPHA   = 90;
constexpr int BOSS_BULLET_DAMAGE            = 1;
constexpr int SCORE_BOSS                    = 5000;
constexpr int BOSS_DEATH_EXPLOSIONS         = 8;
constexpr float BOSS_DEATH_EXPLOSION_DELAY  = 0.2f;
constexpr int BOSS_DEATH_SPREAD             = 36;
constexpr float BOSS_MUSIC_PITCH            = 1.2f;

// Audio
constexpr float MUSIC_VOLUME                = 0.3f;
constexpr float SFX_VOLUME                  = 0.8f;
constexpr int AUDIO_MAX_SFX                 = 16;

// Spawner
constexpr float SPAWNER_SIDE_Y              = 60.0f;
constexpr float SPAWNER_DIFFICULTY_STEP     = 0.25f;

// Get ready
constexpr float READY_DURATION              = 2.0f;
constexpr float READY_BLINK_RATE            = 4.0f;

// HUD
constexpr float HUD_MARGIN                  = 10.0f;
constexpr float HUD_LABEL_SPACING           = 8.0f;
constexpr float HUD_WAVE_X                  = 480.0f;
constexpr float HUD_LIFE_ICON_SCALE         = 0.5f;
constexpr float HUD_LIFE_ICON_SPACING       = 4.0f;
constexpr int HUD_ENERGY_BORDER             = 2;
constexpr float HUD_ENERGY_LOW_PERCENT      = 0.3f;
constexpr float HUD_BOSS_BAR_Y              = 12.0f;
constexpr int HUD_BOSS_BAR_WIDTH            = 180;
constexpr int HUD_BOSS_BAR_HEIGHT           = 10;
constexpr int HUD_BOSS_BAR_BORDER           = 1;

// Screens
constexpr float SPLASH_DURATION             = 8.0f;
constexpr float SPLASH_FADE_TIME            = 0.5f;
constexpr int MENU_ITEM_COUNT               = 5;
constexpr float MENU_FIRST_Y                = 230.0f;
constexpr float MENU_ITEM_SPACING           = 36.0f;
constexpr float MENU_ARROW_SPACING          = 14.0f;
constexpr float MENU_TEXT_SCALE             = 1.0f;
constexpr float MENU_TEXT_SPACING           = 22.0f;
constexpr float MENU_SCORE_SPACING          = 20.0f;
constexpr float GAME_OVER_TITLE_Y           = 150.0f;
constexpr float GAME_OVER_SCORE_Y           = 240.0f;
constexpr float GAME_OVER_HIGH_SCORE_Y      = 280.0f;
constexpr float GAME_OVER_ENTER_Y           = 400.0f;
constexpr float GAME_OVER_TEXT_SCALE        = 2.0f;
constexpr int PAUSE_ITEM_COUNT              = 2;
constexpr float PAUSE_TITLE_Y               = 170.0f;
constexpr float PAUSE_TITLE_SCALE           = 2.0f;
constexpr float PAUSE_FIRST_Y               = 250.0f;
constexpr float PAUSE_ITEM_SPACING          = 36.0f;

// Level
constexpr float LEVEL_SCROLL_SPEED          = 60.0f;
constexpr int LEVEL_MAX_ISLANDS             = 8;
constexpr int LEVEL_SEA_TILE_SIZE           = 30;
constexpr int LEVEL_ISLAND_RADIUS           = 45;
constexpr int LEVEL_RESPAWN_SPAN            = 400;
constexpr int LEVEL_PLACE_ATTEMPTS          = 16;
