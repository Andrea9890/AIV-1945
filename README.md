# 1945

Vertical scrolling shoot 'em up.

AIV Videogame Programming, 3rd year

## Features

- 640x480 window at 60 FPS with an icon
- Game state machine: Splash, Menu, Playing, Game Over
- Sprite atlas loaded from `assets/1945_atlas.png`, with one rectangle per sprite
- Frame animations over consecutive sprites, looping or one-shot
- Vertically scrolling sea with randomly rotated islands. When an island leaves the bottom of the screen it reappears at the top and the position is chosen to avoid other islands
- Player's plane: moves in 8 directions, stays inside the screen, has animated sprite and a shadow
- Entity pool: fixed number of slots allocated once
- Player shooting: bullets taken from an entity pool with a cooldown. The bullets are released when reach the top screen edge (logged spawn and despawn)
- Enemies: three types with hp, hitbox and animated sprite. Four behaviors: straight, diagonal, zigzag and stop and go. Released when leave the screen
- Enemy shooting: each enemy fires after a random delay, straight down or aimed at the player depending on type
- Waves: enemies spawn from a table of 10 waves. The spawner reports when the last wave is done
- Collisions: player bullets damage enemies and give score by type, enemy and player bullets cancel each other, enemies and enemy bullets take energy from the player
- Lives and energy: at zero energy the player loses a life and gets full energy back. When hit will be invulnerable for 3 seconds, blink and ignore inputs
- Explosions: small on a killed enemy, a ramming enemy and when two bullets cancel each other, big for the big enemy and when the player loses a life
- Bitmap font: text and numbers drawn with the letters of the atlas, with scale and tint. Score, wave, game over, menu entries drawn as sprites from the atlas
- Audio: background music and sound effects played by name from a table
- HUD: score and wave at the top, lives and energy bar at the bottom right that turns red when low hp
- Splash screen: image that fades in, then goes to the menu after 8 seconds or on any key
- Main menu: Play Game, Controls, Credits, Scoring and Quit with an arrow on the selected item, selection wraps around. Controls, Credits and Scoring are "sub-screens"
- Game over screen: final score and high score, `Enter` goes back to the menu. The high score is saved in `highscore.dat` next to the exe
- New game: `GameReset` empties every pool and restores player, level, spawner and score
- Get ready: at the start of a game `GET READY!` blinks for 2 seconds. The player can move and the enemy spawner waits
- Perks: a killed enemy can leave a `POW` that slowly falls down. The yellow one gives +1 life (up to 5), the red one makes the plane shoot three bullets in three directions at once for 8 seconds
- Boss fight: after the last wave the boss comes from the top, stops and moves from side to side. Two phases by hp left: phase 1 straight bursts, phase 2 five bullets spread out and faster movement (under half hp). Ramming the boss costs a life
- Boss death: chain of big explosions, +5000 points, then the waves start again faster and the next boss has more hp
- Pause: Pressing `Esc` pauses the game and shows a menu with `CONTINUE` and `QUIT TO MENU`

## Controls

| Key | Action |
|---|---|
| Any key | Skip the splash or automatically goes to the menu in 8 seconds) |
| `Up` / `Down` | Change the menu selection |
| `Enter`| Confirm in the menu. Playing → Game Over → Menu |
| Arrow keys or `WASD` | Move the plane (Playing only)|
| `Space`| Shoot, hold to keep firing (Playing only)|
| `F1`| Show or hide the hitboxes (Playing only)|
| `Esc`| Back from Controls, Credits and Scoring. Playing: open the pause menu, or continue if already paused |

## Code

Headers files are in `include/<area>/`, source files in `src/<area>/`.

- `src/main.c`: opens the window and audio device, runs the Update/Draw loop, cleans up
- `include/config.h`: game constants (window, player, bullets, enemies, collision, explosions, perks, boss, audio, HUD, screens, menu, level)
- `core/game`: the `Game` struct, state machine, input reading, `GameReset`, `paused` flag with `GamePause`/`GameResume`, player bullet, enemy bullet, enemy, explosion and perk pools and font. Loads the high score at start and saves it. Creates the boss when the waves are done
- `core/entity_pool`: slots of the same size with an active flag using on `AivArray`, `EntityPoolClear` frees all the slots
- `gfx/atlas`: loads the atlas, makes the black behind the texts transparent, holds the sprite rectangles (`SpriteId`) and draws the sprites
- `gfx/bitmap_font`: table with one rectangle for each character (A-Z, `.`, `!`, `:`, 0-9), draws and measures text and numbers
- `gfx/animation`: frame sequence with frame time, looping and reset
- `ui/hud`: `HudDraw` draws score, wave, boss hp bar, lives and energy bar
- `ui/screens`: splash screen, `ScreensUpdateSplash` runs the timer and goes to the menu, `ScreensDrawSplash` draws the fading image. Menu: `ScreensWrapIndex`, `ScreensUpdateMenu` and `ScreensDrawMenu`. Pause menu: `ScreensUpdatePause` and `ScreensDrawPause`. Game over: `ScreensDrawGameOver`
- `world/level`: scrolling sea and islands
- `world/player`: position, movement, sprite and shadow of the plane, fire cooldown, energy, lives, invulnerability, blinking and the special bullets timer
- `world/bullet`: bullet data, fire, movement, release off screen and drawing
- `world/enemy`: enemy data, types, behaviors, spawn, movement, shooting, release off screen and drawing
- `world/boss`: `BossCreate`/`BossDestroy`, side to side movement, two phases by hp, straight and spread shots, hitbox, drawing
- `world/perk`: perk data and types, drop chance, spawn, falling movement, release off screen, `PerkApply` and drawing
- `world/explosion`: explosion data, small and big size, spawn, one-shot animation, release at the end and drawing
- `systems/collision`: hitbox from a sprite, rectangle check, `CollisionUpdate`: player bullet and enemy, enemy bullet and player bullet, enemy and player, enemy bullet and player, perk and player. Spawns the explosions and the perks. `CollisionUpdateBoss`: player bullet and boss, boss and player
- `systems/spawner`: wave table, timer and enemy spawn, `finished` flag after the last wave, `SpawnerRestart` with a higher difficulty multiplier
- `systems/game_audio`: sound effect table, loads the sounds and the music, plays an effect by name, updates the music stream, boss music with a higher pitch, pause and resume of the music
- `aiv/aiv_array`: dynamic array with push, remove, clear and sort functions
- `aiv/aiv_map`: hash map with a fixed number of buckets
- `assets/`: project assets (GFX & SFX)

## Changelog

### 0.28 - Pause menu
- Pauses the game and shows a menu with `CONTINUE` and `QUIT TO MENU`

### 0.27 - Boss fight
- `Boss` allocated with `BossCreate` when the last wave is done and freed with `BossDestroy` on death, `GameReset` and `GameDeinit`
- Two phases by hp with straight and spread shots, hp bar drawn in the HUD
- On death chain of explosions, then `SpawnerRestart` starts the waves again with a higher multiplier

### 0.26 - Perks
- `Perk` spawn, update and draw using an `EntityPool`. Killed enemies drop one with a chance set in `config.h`
- `PerkApply`: `PERK_LIFE` gives +1 life up to `PLAYER_MAX_LIVES`, `PERK_SPECIAL_BULLETS` starts a timer on the player and the plane shoots three bullets at once
- Special bullets has a timer that expires after 8 seconds

### 0.25 - Get ready
- `readyTimer` in `Game` counts down 2 seconds at the start
- `GET READY!` sprite blinks while the timer runs

### 0.24 - Game over
- Game over screen with the final score, the high score and the "press enter" text
- High score saved with `SaveFileData` in `highscore.dat` and read with `LoadFileData` at start
- EntityPool refactoring: `EntityPoolClear` replaces the three clear functions of bullets, enemies and explosions

### 0.23 - Main menu
- `ScreensUpdateMenu` and `ScreensDrawMenu`: up and down selection with wrap, `Enter` to confirm
- Play Game calls `GameReset` and starts the game, Quit closes it. Controls, Credits and Scoring are "sub-screens" of the menu, `Esc` goes back
- Menu music and selection sounds

### 0.22 - Splash screen
- `ScreensUpdateSplash` and `ScreensDrawSplash`: `splash-screen.png` fades in
- Goes to the menu after 8 seconds (`SPLASH_DURATION` in `config.h`) or on any key

### 0.21 - Audio
- `GameAudio` loads the sounds and the music, `GameAudioPlaySfx` plays an effect by name from a table
- Music and effects volumes in `config.h`

### 0.20 - HUD
- `HudDraw` drawn last: score, wave, lives and the atlas energy bar
- The bar fill is green and turns red under 30% energy

### 0.19 - Bitmap font
- `BitmapFont` with one rectangle for each character: draw text, draw number and measure text
- Score, wave, game over, menu entries drawn as sprites from the atlas

### 0.18 - Explosions
- `Explosion` spawn, update and draw using an `EntityPool`, small and big size
- Spawned on enemy killed, enemy hit the player, bullets cancel each other and when the player loses a life

### 0.17 - Player damage
- `PlayerHit` removes energy, at zero it removes a life and starts 3 seconds of invulnerability with blinking
- Input and collisions ignored while invulnerable
- Game Over when the last life is lost

### 0.16 - Collision
- `CollisionUpdate`: player bullet and enemy, enemy bullet and player bullet, enemy and player, enemy bullet and player
- Score by enemy type, `PlayerHit` removes energy
- Hitboxes shown on `F1`

### 0.15 - Spawner
- "Table" of 10 waves read by `SpawnerUpdate` as replace for the random spawn every 1.5 seconds
- `finished` set to true after the last wave

### 0.14 - Enemy shooting
- Enemy bullet pool and a random fire timer
- Straight and aimed shots decided by enemy type

### 0.13 - Enemy behaviors
- Diagonal, zigzag and stop and go behaviors

### 0.12 - Enemy
- `Enemy` spawn, update and draw using an `EntityPool`
- Enemy types and straight behavior and enemy released when leave the screen
- Spawn of an enemy every 1.5 seconds

### 0.11 - Testing clean up
- Removed the F1 atlas test screen and the pool test in Playing state

### 0.10 - Player shooting
- `Bullet` fire, update and draw, using an `EntityPool`
- Player shoot, shoot cooldown and bullet release when reach top screen edge

### 0.9 - Entity pool
- `EntityPool` with create, get, release and destroy using on `AivArray`
- Added pool logging in Playing state to debug

### 0.8 - Collections
- `AivArray` and `AivMap`, ported and modified from the aiv-collections

### 0.7 - Player movement and animation
- Player's plane with 8-direction movement, clamped to the screen edges
- Animated sprite and a shadow under the plane
- Input is read into a struct (direction and fire)

### 0.6 - Scrolling level
- Scrolling sea with islands that reappear at the top, placed to avoid other islands

### 0.5 - Animations
- Frame animations with frame time, looping and reset
- Test screen on F1 with testing animation

### 0.4 - Atlas, sprite rectangles and test screen
- Sprite atlas with a table of rectangles
- Test screen on F1 with every sprite and an animation

### 0.3 - Window
- Window with an icon

### 0.2 - Game state machine adn configuration
- Splash, Menu, Playing, Game Over state machine and `config.h` for the constants

### 0.1 - Project structure
- Folder structure, raylib included in the repository, CMake build