# Capcom vs. SNK 2: playing

`cvs2.exe` runs the arcade game or the Dreamcast version; `cvs2dc.exe` only the Dreamcast's. On Linux the
`.AppImage` runs both. No game data comes with it.

## The game's data

- The arcade: MAME's `cvs2mf` set (GDL-0007A, Japan), its `cvs2` set (GDL-0008, the US disc), or both, in
  `roms/cvs2` beside the executable: the GD-ROM, `gdl-0007a.chd` or `gdl-0008.chd`, and the zip with its PIC,
  `cvs2gd.zip` (or `cvs2.zip`), the same for both. The CHD can also be in a `cvs2`, `cvs2mf` or `cvs2gd` folder
  there, as MAME keeps it. The game's image already decrypted, `SNKGD_SL.BIN` (the US disc's
  `SNKGD_SL_0008.BIN`), works there too.
- The Dreamcast: your own Japanese disc (T-1249M) in `disc`, as an image or as its files:
  - a `.chd`;
  - a `.gdi` with its track files;
  - a `.cue` with its `.bin` tracks (Redump's set);
  - an `.iso` of track 3, or track 3's `.bin` on its own;
  - or the files already extracted (`1ST_READ.BIN` and the rest).

  An image is read where it is.

Other folders can be set in `cvs2.cfg` (`arcade = ...`, `dc = ...`) or given on the command line
(`cvs2 --dc D:\games\cvs2-disc`). With both found it asks which to play, once, in its own window: left and
right, then A or Enter (B or Escape quits); the mouse works too. `mode = arcade` or `dc` in `cvs2.cfg` keeps the
answer; take it out to be asked again. If something is missing, it says what and where; put it there and press
A or Enter. The game never opens a system dialog, so all of this works with a controller in Steam's Game Mode.

## Keys

|                 | Player 1        | Player 2        |
|-----------------|-----------------|-----------------|
| move            | arrows          | I J K L         |
| punch (L, M, H) | A S D           | R T Y           |
| kick (L, M, H)  | Z X C           | F G H           |
| start           | 1               | 2               |

5 is a coin, 9 service. F2 is the arcade's test button: it runs the arcade's own test program (the game's
settings, its book-keeping and the board's tests), with player 1's controls; its EXIT goes back to the game.

- F1: the controls screen (or Back with the right shoulder held). Enter sets a control from the next key
  or button, Delete puts it back, Escape closes. It also sets the renderer, the picture, the sprites, the HUD,
  the scaling, full screen, the arcade disc, the sound limit, the arcade's free play or the Dreamcast's unlock, and the
  Dreamcast's language.
- F3: frame times.
- F9: switch between the arcade and the Dreamcast.
- F10: scaling (integer, fit, stretch). F11 or Alt+Enter: full screen.
- Escape: quit.

Controllers: the first plugged in is player 1's, the second player 2's.

| Button                 |                     |
|------------------------|---------------------|
| d-pad, left stick      | move                |
| West (X), North (Y)    | light, medium punch |
| left or right shoulder | heavy punch         |
| South (A), East (B)    | light, medium kick  |
| left or right trigger  | heavy kick          |
| Start                  | start               |
| Back                   | coin                |

An arcade stick's top row punches and its bottom row kicks, as on the cabinet.

## Settings

F1 sets the picture while you play. `cvs2.cfg` beside the executable keeps every setting, each explained there.
The game writes it at its first start with every setting commented out, each with its default and a note: to
change a setting, remove the # at the start of its line and set its value. A newer version adds the settings it
brings to an older file, at its end, and leaves your own lines as they are. The log says what it read.

### Renderer (`renderer`)

- **GPU** (`gpu`, the default): the graphics card draws the game larger than the arcade's 640 by 480, so 3D
  stages, polygons and effects come out sharp at your screen's resolution. It needs Vulkan or Direct3D 12.
- **GL** (`gl`): for an older card with neither, OpenGL draws the game (OpenGL 2.1 is enough), larger too, but
  without the GPU's aa, sprites and HUD settings. The game uses it by itself when the GPU can't start.
- **Soft** (`soft`): the CPU draws the arcade's own 640 by 480, as the board did. For a PC whose graphics card
  can't run the game; the game uses it by itself when neither of the others can start. It needs a fast CPU: four
  cores or more for a steady 60 frames a second.

F1's RENDERER row shows the one drawing. From SOFT it tries the GPU, then GL.

### Picture, on the GPU or GL (`resolution`, `aa`)

The game is drawn at a whole multiple of 640 by 480, the size it is shown at (with `scale = fit`, the next
multiple up, filtered down to the window). F1's PICTURE row shows the size it draws at in your window. Each step up
draws more pixels, so a slower card should stay at **auto**.

| F1               | cvs2.cfg            | drawn at, full screen at 1080p | at 1440p       | at 4K (2160p)  |
|------------------|---------------------|--------------------------------|----------------|----------------|
| auto             | `resolution = auto` | 1280 by 960                    | 1920 by 1440   | 2560 by 1920   |
| auto, aa 2x      | `aa = 2`            | 2560 by 1920                   | 3840 by 2880   | 5120 by 3840   |
| auto, aa 3x      | `aa = 3`            | 3840 by 2880                   | 5760 by 4320   | 7680 by 5760   |
| auto, aa 4x      | `aa = 4`            | 5120 by 3840                   | 7680 by 5760   | 7680 by 5760   |
| 1x, the arcade's | `resolution = 1`    | 640 by 480                     | 640 by 480     | 640 by 480     |

That is with `scale = integer`, the default. aa smooths the edges by drawing larger still and filtering down;
7680 by 5760 (12 times) is the most. `resolution` takes any multiple from 1 to 12. GL draws at the same sizes
without the aa; on a slow card, `resolution = 1` asks the least of it.

### Picture, in software (`render`)

| F1           | cvs2.cfg            | what it does                                                     | time a frame |
|--------------|---------------------|------------------------------------------------------------------|--------------|
| exact        | `render = exact`    | every pixel as the arcade's PowerVR2 draws it                    | all of it    |
| fast         | `render = fast`     | the nearest texel, no texture smoothing                          | about 3/4    |
| lite+fast    | `render = lite+fast`| fast, drawn with integers: very close to exact, a little quicker | about 2/3    |
| fast+half    | `render = fast+half`| drawn at 320 by 240, each pixel shown as four; small text blurs  | about 1/4    |

`cvs2.cfg` also takes `lite` on its own (texture smoothing kept), `half`, `nofog` (no fog) and `nosort`
(see-through effects not sorted per pixel). The CPU draws on all its cores.

### Sprites (`sprites`, GPU only)

How the characters and other flat pictures look when drawn larger:

- **sharp** (default): the characters keep their pixels, crisp at any size.
- **smooth**: their pixels smoothed.
- **pixel**: no smoothing at all.
- **arcade**: the arcade's own filtering.

### HUD (`hud`, GPU only)

The timer, gauges, words and menus:

- **arcade** (default): in the arcade's own pixels.
- **smooth**: smoothed.
- **sharp**: drawn as the sprites are.

### The window

- F10, F1's SCALE, or `scale`, sets how the picture fits the window:
  - **integer** (default): the largest whole multiple of 640 by 480 that fits: 1280 by 960 on a 1080p screen,
    1920 by 1440 on a 1440p one, 2560 by 1920 at 4K.
  - **fit**: as large as it fits, at 4:3.
  - **stretch**: the whole window.
- Round a picture smaller than the window: CvS2's diamonds (`pillars = on`, the default) or black (`pillars = off`);
  F1's SCALE sets them too.
- Full screen: F1's FULL SCREEN, or `fullscreen`:
  - **off** (default): a window.
  - **desktop**: the whole screen, at the desktop's resolution and refresh rate.
  - **exclusive**: the whole screen in a display mode of the game's own: the desktop's resolution, at the highest
    refresh rate that is a whole number of times the game's 60 frames a second (240 or 120 Hz, else 60), for the
    least delay; `refresh = 60` asks for 60 Hz. Alt+Tab gives the desktop back its own. Not on Wayland, where it is
    desktop. With variable refresh (G-Sync, FreeSync) on, the display follows the game's own 59.94 frames a second;
    without, each frame is shown for the same number of refreshes, the game a hair faster (60.02 at 240 Hz) so none
    is shown longer. `vrr = auto` asks NVIDIA's driver; with another card, set `vrr = off` for a display without
    variable refresh (or with it turned off), `on` for one with.
- F11 or Alt+Enter: full screen on and off, as the kind chosen last (kept as `fullscreen_kind`, so the next start
  too).

Why integer: the arcade shows 640 by 480 on a 4:3 monitor, and draws every pixel of its art as a whole number
of those pixels, from a corner on a whole pixel: a fighter's pixel is 2 by 2 (1 by 2 for Guile, Dhalsim, Sakura,
Cammy, Morrigan, Dan and Rolento, drawn finer across), the HUD's and the text's 1 by 1. A whole multiple keeps every
one the same size; at fit on a 1080p screen (2.25 times) a fighter's pixels come out 4 and 5 wide by turns.

### Arcade disc (`version`)

With both arcade discs there, F1's ARCADE DISC picks one: AUTO (GDL-0007A), GDL-0007A or GDL-0008, kept as
`version = auto`, `0007a` or `0008`. It takes effect from the next start; until then the row says which disc is
playing now. `cvs2 --version 0008` picks one for a single run.

### Free play (`freeplay`, the arcade)

F1's FREE PLAY, or `freeplay = on`: games start with START, no coins. It takes effect at once.

### Country (`country`, the arcade)

The country the board is set to, which the game's text and a few of its rules follow (the fighters' Japanese
names and texts, or the US warning): `country = auto` (the default) follows the disc, GDL-0007A (MAME's `cvs2mf`)
playing as Japan and GDL-0008 (`cvs2`) as the USA; `country = usa` or `japan` sets it for both, from the next
start. Fightcade's board is a Japanese one, whichever disc. The game keeps its settings for one country, so a
change of country resets the arcade's settings (the test program's) to that country's defaults, once.

### Unlock (`unlock`)

`unlock = all` (or `on`, `yes` or `1`, in any case; `earned`, the default, or `off`) opens what the game keeps
hidden, from the next game on; the log says `unlock: all` or `unlock: earned` as each game starts:

- The arcade, both discs: Evil Ryu, Orochi Iori, Shin Akuma and God Rugal (Shin Gouki on GDL-0007A, Ultimate Rugal
  on GDL-0008) on the select screen, which the arcade keeps closed to everyone. The arcade picks the stages itself,
  so the bosses' two stages stay the bosses'. Set it in `cvs2.cfg` (or `CVS2_UNLOCK=1`): F1's row on the arcade is
  free play.
- The Dreamcast, with F1's UNLOCK too: Shin Akuma and God Rugal, the two hidden stages, and the options' secrets:
  the groove edit mode, the extra options, edited grooves over 4000 points, the bosses' code (light and medium
  punch held as an arcade game starts) and the whole music test. A fighter's extra colour stays the one you make in
  the colour edit mode.

The memory card keeps only what you really won, as it was; a groove saved with more than 4000 points stays yours,
and stays out of network games, as the game has it.

### Language (`language`, the Dreamcast)

The Dreamcast version can play in English with Derek Pascarella's English translation patch, release 1.2
(https://github.com/DerekPascarella/Capcomvs.SNK2-EnglishPatchDreamcast/releases/tag/1.2). Download its `.dcp`
(the Universal Dreamcast Patcher file) and put it in `disc`, or beside the executable; don't patch the disc. At the
next start the game asks once whether to install it: it applies the patch to the disc's files, checks each against
the patch's own result, and keeps them in `CVS2ENG.PAK` in `disc` (about 5 MB). The disc stays as it is, and the
`.dcp` can be removed after.

`language = en` plays in English (installing the patch first, without asking, if its `.dcp` is there) and
`language = ja` in Japanese; F1's DC LANGUAGE sets it, from the next start. The menus, the command lists, the win
quotes, the story's lines and the endings are the patch's. The mode select keeps the network mode as the disc has it
(the patch's Bonus Mode and its PAL setting are not taken). The patch is for the Japanese disc, 1.001, as
Redump has it; any other disc, or an image already patched, plays as it is.

### Console (Windows)

`console = yes` opens a console beside the game with what it reports: the data it found, the controllers,
and why it stopped if it does. It is off by default. Started from a terminal, the game writes there anyway; to
keep it in a file, `cvs2.exe > log.txt 2>&1` in cmd, or `.\cvs2.exe 2>&1 | Out-File log.txt` in PowerShell.

## Sound

The game's own sound driver plays it, as on the board. Where loud voices meet the music, the board's mix clips;
F1's SOUND LIMIT, or `sound_limit = on`, keeps the sound within range instead, at once. It is off by default, so
the PC plays the board's mix exactly. To turn the sound off, start the game with `CVS2_SOUND=0` set.

## Saves

The Dreamcast's memory card is `vmu_save_A1.bin` beside the executable, the same file Flycast uses. The
arcade keeps its settings and book-keeping in `eeprom.bin` and `backup.bin` there, and the US disc its own in
`eeprom-0008.bin` and `backup-0008.bin`.

## Linux and a Steam Machine

The Linux build is one file, `CvS2-VERSION-i686.AppImage`, a 32-bit x86 program. It needs only the system's 32-bit
C library, FUSE (to open the AppImage) and, for the GPU renderer, its 32-bit Vulkan driver (for GL, its 32-bit
OpenGL one): SteamOS and Steam install them. Unpack the archive in a folder you can write to (your home folder):
the game's data, `cvs2.cfg` and the saves stay beside the AppImage.

On a Steam Machine or Steam Deck, in Desktop Mode: unpack it (say into `~/Games/cvs2`), put the game's data in
`roms/cvs2` and `disc` there, then in Steam choose Games, "Add a Non-Steam Game to My Library", Browse, and pick
the `.AppImage`. Back in Game Mode it is in the library; the controller works as on a PC. To start one version
directly, put `--arcade` or `--dc` in its Launch Options.
