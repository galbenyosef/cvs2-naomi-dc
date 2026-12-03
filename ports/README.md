# Ports

Capcom vs. SNK 2 on PC (Windows and Linux), Nintendo 3DS, PSP and MiSTer: the NAOMI arcade game from either of its
GD-ROMs (the Japanese GDL-0007A, *Millionaire Fighting 2001*, and the American GDL-0008, *Mark of the Millennium
2001*) and the Japanese Dreamcast version (*Millionaire Fighting 2001*). It is not an emulator. The
decompiled game, the rest of this repository, is compiled for each machine, and the port does what the NAOMI board
(with its GD-ROM and DIMM board), the Dreamcast and Sega's libraries did. The ports grew from the Marvel vs. Capcom 2
ports' layers (the NAOMI and Dreamcast hosts, the renderers and the front ends).

To play on Windows, unzip a release, put the game's data in `roms/cvs2` and `disc` beside `cvs2.exe`, and run it;
`PLAYING.md` has the keys and settings. On Linux the same, with the `.AppImage`. For the 3DS, see [3DS.md](3DS.md);
for the PSP, which plays the Dreamcast version only, [PSP.md](PSP.md); for the MiSTer, with the Pinedra GPU core,
[MISTER.md](MISTER.md). [OSC.md](OSC.md) has the fight's state sent over the network, for scoreboards and lights
(PC, Linux and MiSTer).

**No game data is included.**

- The arcade, either disc or both: MAME's `cvs2mf` set (GDL-0007A, Japan) or `cvs2` set (GDL-0008, the US disc) in
  `roms/cvs2`, the GD-ROM `gdl-0007a.chd` or `gdl-0008.chd` with the zip of its PIC, `cvs2gd.zip` (or `cvs2.zip`),
  the same for both; or the game's image already decrypted, `SNKGD_SL.BIN` (the US disc's `SNKGD_SL_0008.BIN`).
- The Dreamcast: your own Japanese disc (T-1249M) in `disc`, as any one of these.

| What                                   | Example                                                 |
|----------------------------------------|---------------------------------------------------------|
| a CHD                                  | `Capcom vs. SNK 2 (Japan).chd`                          |
| a GDI with its tracks                  | `disc.gdi`, `track01.bin`, `track02.raw`, `track03.bin` |
| a CUE with its BINs (Redump's set)     | `Capcom vs. SNK 2 (Japan).cue` and its three `.bin`s    |
| track 3 alone, raw or as an ISO        | `Capcom vs. SNK 2 (Japan) (Track 3).bin`, `cvs2.iso`    |
| the files already extracted            | `1ST_READ.BIN` and the rest                             |

The PC, the MiSTer and the PSP read an image where it is; the PC and the PSP unpack a CHD once, the PC into `disc`
(read in place if it can't), and the 3DS unpacks any image into `disc` at the first start. A CHD's arcade disc is
decrypted once into `SNKGD_SL.BIN` beside it, or in the game's own `roms/cvs2` (on the PC, read in place if neither
can be written). Read in place, a CHD's loads unpack its hunks in the frame that needs them, and the game stutters.

Sound: the AICA's own driver runs on an emulated ARM7 with its DSP, and the port decodes the Dreamcast's ADX music.

The Dreamcast version plays in English with Derek Pascarella's English translation patch (release 1.2), from the
player's own `.dcp`: the port applies it to the disc's files once and keeps the result beside the disc
(`port/dc/dc_eng.c`, `PLAYING.md`). Nothing of the patch is in this repository, only the sizes and CRCs that
identify it and where its program's tables are.

The Dreamcast's network mode goes as far as it can with no server: its menus, the modem settings and the upload
file work, and a dial-up ends at the game's own message that it could not connect. Nothing is plugged into the
serial port (the Neo Geo Pocket link), and the disc's web browser stays unavailable.

Library routines the port lacks are stubs that say so in the log (`port/tools/gen_host.py`).

## How it fits together

- `CMakeLists.txt` compiles the decompilation's C as it is (`CVS2_DECOMP`) four times: as the arcade's game,
  as its test program (`src/test`), as the US disc's game (`TARGET_US`, `CVS2_US`; not on the PSP) and as the
  Dreamcast's program (`TARGET_DC`, with `src/dc`), with the options in `port/include/port_prefix.h` standing in
  for SHC's built-ins. Each program becomes one relocatable object (`arc.o`, `test.o`, `us.o`, `dc.o`) whose only
  global name is `arc_program`, `test_program`, `us_program` or `dc_program`, so all of them link into one
  executable over one host.
- `port/tools/gen_host.py` finds what a program uses that nothing defines: its data left in place, fixed
  buffers, and a stub for each library routine the port lacks yet.
- `port/naomi/` is the board: main RAM mapped at its arcade address (0x0C000000), the game's image from the
  GD-ROM (`naomi_gd.c`: the CHD's sectors decrypted with the PIC's key as the game asks for them), the game run
  as a coroutine, its interrupts, and Sega's library routines as the port implements them. The boot ROM's test
  switch goes from the game to the test program and back.
- `port/dc/` is what the Dreamcast adds: its program from `1ST_READ.BIN`, the disc (gdFs) over a folder or an
  image, Shinobi's calls, the memory card, the ADX music's decoder, and the modem, network and serial port, shut
  off.
- `port/snd/` is the sound: the AICA's ARM7 and DSP, which run the game's own sound driver, and Sega's sound
  libraries' calls over them. `snd_drv.c` is that driver as C (`CVS2_SNDNATIVE`): the PC and Linux interpret it
  (exact); the 3DS, MiSTer and PSP run it as C (mode 3), its state the same but its sounds up to about 1 ms early.
- `port/sdl/` is the PC front end (`start.c` picks the version from the data it finds), `port/ctr/` the 3DS's,
  `port/psp/` the PSP's and `port/mister/` the MiSTer's. `port/sys/` runs the game as a coroutine and makes a
  division by zero give 0, as SHC's code did.
- `port/net/` is netplay (NETPLAY.md): rollback or delay-based sessions on GekkoNet between the PC, Linux and the
  MiSTer, over the game's state saved each frame (`port/naomi/naomi_state.c`), and `port/relay/` the relay a
  host may go through.

## PC (Windows, MSYS2 mingw32)

32-bit, because the game stores addresses in 32 bits. Needs `mingw-w64-i686-gcc`, `-cmake`, `-ninja` and
Python 3, and SDL3: MSYS2's `mingw-w64-i686-sdl3` where it still has one, or the `i686-w64-mingw32` folder of
libsdl's `SDL3-devel-VERSION-mingw.tar.gz`, given as `-DCMAKE_PREFIX_PATH=FOLDER`. From this folder:

    cmake -G Ninja -B build -DCMAKE_C_COMPILER=gcc
    ninja -C build
    build/cvs2 [--arcade | --dc] [FOLDER]

The game's C, its symbols and its tables come from the folder above: each program's routines
(`functions*.tsv`) and the words in it that hold addresses (`pointers*.tsv`). For a separate checkout of the
decompilation, pass `-DCVS2_DECOMP=FOLDER`. `-DCVS2_DC=OFF` builds the arcade's alone.

`cmake --install build --prefix FOLDER` makes a folder to play from: the executables, the DLLs and`
PLAYING.md` (from `port/dist`). The game makes `cvs2.cfg` at its first start, every setting it reads listed
commented out with its default (`settings[]` in `port/sdl/start.c`), and adds to an older one each setting it
doesn't name, leaving the player's lines as they are; no package ships one, so an upgrade never replaces it.

Both versions run at 59.94 frames a second by default, the Dreamcast's VGA (858 by 525 at 27 MHz), whatever the
monitor's refresh rate: a timer paces every renderer, and vsync only times each present to a refresh. The arcade
board runs a little slower: its Kamui library sets 852 by 530 at 31 kHz (59.79 Hz) and 852 by 537 interlaced at
15 kHz, a frame each field (59.01 Hz). `rate` in `cvs2.cfg` (`dc`, `arcade`, `arcade15` or 57 to 61) sets the timer
and each frame's sound together; the music keeps its own tempo, each cue on its frame. Where vsync would hold the game
back (a display slower than the rate, by its mode or measured: frames late with vsync on and in time without), it is
turned off and the log says so; `vsync = on` or `off` decides it instead. `CVS2_FPS=n` sets any rate for a test, and
`CVS2_FPS=0` runs as fast as it can.

The GPU draws the picture through SDL_GPU (Direct3D 12 or Vulkan), by the PowerVR2's rules, at a whole multiple of
640 by 480: by default the largest the window holds, with CvS2's ground and diamonds in the borders
(`port/sdl/front_art.c`). `cvs2.cfg`'s `scale`, `pillars`, `resolution`, `aa`, `sprites` and `hud` change that;
`PLAYING.md` has each. Whole multiples suit the game: it draws every pixel of its art as whole pixels of its 640 by
480 frame (a fighter's 2 by 2, `char_disp.c`; the HUD's 1 by 1, `nlSprPut`) for a 4:3 monitor, so a whole multiple
keeps them all the same size. Where SDL_GPU can't start (a card with neither Vulkan nor Direct3D 12), OpenGL
draws the frame's lists with its fixed function as the MiSTer's does (`port/render/rd_gl1.c`), in SDL's OpenGL
renderer's context (`port/sdl/gl_sdl.c`), at the same sizes, without aa or the sprites' and HUD's modes;
`renderer = gl` asks for it. `renderer = soft`, or neither starting, draws in software at 640 by 480 on all the
CPU's cores; test runs draw in software unless `cvs2.cfg` names a renderer. `-DCVS2_SDL3=OFF` builds with SDL2
(`mingw-w64-i686-SDL2`): software only, with black borders.

`build/cvs2dc` is the Dreamcast alone. Test runs show no message boxes and run as fast as they can unless
`CVS2_FPS` is set:

- `CVS2_FRAMES=n` stops after n frames; `CVS2_SHOT=n,m,...` saves those frames as `shot_n.bmp` (on the GPU, the
  window's picture at 640 by 480; with `CVS2_SHOT_SCREEN=1` the whole window, borders and all);
- `CVS2_PRESS=n:key,...` has player 1 press start, up, down, left, right or b1 to b6 at frame n, and
  `n:coin`, `n:service`, `n:test` and `n:switch` put a coin in, press the service or test button, or switch
  versions;
- the arcade's unless `--dc`; no memory card unless `CVS2_VMU=FILE` (a missing file is a blank card);
  `eeprom.bin` and `backup.bin` in the current folder; only `CVS2_FREEPLAY`, `CVS2_UNLOCK` and `CVS2_SNDLIMIT`
  (0 or 1, on every host) and `CVS2_COUNTRY` (auto, usa or japan), not `freeplay =`, `unlock =`, `sound_limit =`
  or `country =`: the arcade's gates play GDL-0007A as Japan and GDL-0008 as the USA;
- `CVS2_CLOCK=seconds` (UTC) fixes the clocks; `CVS2_WAV=FILE` records the sound.

### Controls

The keyboard:

|                     | Player 1 | Player 2 |
|---------------------|----------|----------|
| move                | arrows   | I J K L  |
| punch (L, M, H)     | A S D    | R T Y    |
| kick (L, M, H)      | Z X C    | F G H    |
| start               | 1        | 2        |
| coin                | 5        |          |

Controllers: the first plugged in is player 1's, the second player 2's. Each button is named by its place, with
the Xbox letter after it:

| Button                 |                      |
|------------------------|----------------------|
| d-pad, left stick      | move                 |
| West (X), North (Y)    | light, medium punch  |
| left or right shoulder | heavy punch          |
| South (A), East (B)    | light, medium kick   |
| left or right trigger  | heavy kick           |
| Start                  | start                |
| Back                   | coin                 |

So an arcade stick's top row punches and its bottom row kicks, as on the cabinet. On the Dreamcast, the six
buttons (light punch to heavy kick) are its X Y L A B R. `gamecontrollerdb.txt` beside the executable adds
controllers SDL doesn't know.

| Key                          |                                                                   |
|------------------------------|-------------------------------------------------------------------|
| F1, or Back + right shoulder | the controls screen, over the paused game                         |
| F2                           | the arcade's test button: its test program                        |
| 9                            | the arcade's service button                                       |
| F3                           | the game's and the drawing's time a frame, and the frame rate     |
| F9                           | switch to the other version                                       |
| F10                          | scaling: `integer` (whole multiples), `fit` (4:3) or `stretch`    |
| F11, Alt+Enter               | full screen, `desktop` or `exclusive` (F1's FULL SCREEN)          |
| Escape                       | quit                                                              |

On the controls screen, Enter sets a control from the next key or button, Delete puts its default back, and
Escape closes; it also sets the renderer, the picture, the sprites, the HUD, the scaling and its borders, full
screen, the arcade disc, the sound limit and output, and the arcade's free play or the Dreamcast's unlock.
`cvs2.cfg` keeps the controls, a line each (`p1 b1 = key:A, pad:x`), and the settings, the scaling and the
window's size.

F2 runs the arcade's own test program (the game's settings, its book-keeping and the board's tests); its EXIT goes
back to the game. Free play is the board's setting, not the test program's: F1's FREE PLAY or `freeplay = on` in
`cvs2.cfg` sets it, at once (the game reads `nlaGetCreditConf`'s answer as it goes). `unlock = all` (and F1's UNLOCK
on the Dreamcast) opens the hidden fighters for each game (`match_conf_set`): on the arcade the four it never opens;
on the Dreamcast both bosses and the two hidden stages, and the options' secrets through
`OPTION_OPEN`, which leaves `CS_Option_Work` as won. None of it reaches what the memory card saves.

Saves are kept beside the executable: the Dreamcast's memory card as `vmu_save_A1.bin` (a VMU's 128 KB flash
image, as Flycast keeps it), the arcade's settings and book-keeping as `eeprom.bin` and `backup.bin` (the US
disc's apart, as `eeprom-0008.bin` and `backup-0008.bin`).

## Linux (32-bit x86)

The PC build for Linux (a Steam Machine, or any x86-64 system with 32-bit libraries): `i686`, as on Windows. The
release's is built in `tools/linux/Dockerfile`'s image (Debian bullseye's i386 gcc and SDL 3 built there) by
`sh tools/linux/build.sh VERSION OUTDIR`, which writes `cvs2-linux-VERSION.tar.gz`: the Windows zip's files, with
`CvS2-VERSION-i686.AppImage` for the executable. Run from an AppImage, the game keeps its data, `cvs2.cfg` and
saves in the AppImage's folder. Beside it is `cvs2-relay`, the netplay relay as one static 64-bit file
(`tools/linux/relay.sh VERSION OUTDIR`, which the release also attaches on its own). Elsewhere, with gcc's 32-bit
libraries and an i686 SDL3:

    cmake -G Ninja -B build-linux -DCMAKE_C_FLAGS=-m32 -DCMAKE_PREFIX_PATH=SDL_PREFIX
    ninja -C build-linux

## 3DS (devkitARM, libctru, citro3d)

With `DEVKITPRO` set:

    cmake -G Ninja -B build-3ds -DCMAKE_TOOLCHAIN_FILE=port/cmake/3ds-native.cmake
    ninja -C build-3ds

That makes `cvs2.3dsx`, and `cvs2.cia` too when `makerom` and `bannertool` are on the path; the icon, the
CIA's banner and its sound, and the screens' ground (`background.png`), are made at configure time by
`port/tools/art.py`, from `port/data/art`. Everything is in
`sdmc:/3ds/cvs2`: `cvs2.cfg`, `roms/cvs2` and `disc` as on the PC, and `cvs2.log`.

The arcade's data is read from its decrypted image, `roms/cvs2/SNKGD_SL.BIN` (the US disc's `SNKGD_SL_0008.BIN`),
which the first start makes from the CHD (`naomi_rom_make_image`), in 64 KB blocks through a cache of what memory
allows, a thread on the other core reading ahead (`port/ctr/ctr_rom.c`). On an Old 3DS the CIA asks for the 80 MB
memory mode, which leaves about 2.3 MB for that cache once main RAM (32 MB), the program and the GPU's memory are
taken; a 3dsx's 64 MB leaves too little for the arcade, so there the 3dsx maps the Dreamcast's 16 MB and plays it
alone. A New 3DS gets 124 MB. The arcade's test program draws its menu with the NAOMI library's debug text
(`nlPrintf`), which the 3DS shows on the bottom screen (`ctr_options_print`).

## PSP (pspdev)

The Dreamcast version alone: the arcade's needs 32 MB of game RAM, more than the PSP has to spare.

    psp-cmake -G Ninja -B build-psp
    ninja -C build-psp

That makes `EBOOT.PBP`, which goes in `ms0:/PSP/GAME/CVS2` with the disc in its `disc` folder.

## MiSTer

The game runs on the MiSTer's ARM, with the Pinedra GPU core drawing its picture, and has a launcher of its own for
each version; [MISTER.md](MISTER.md) is the player's guide. `sh tools/mister/build.sh VERSION OUTDIR` (Linux, or
Git Bash with Docker Desktop) builds the package as the releases are made: the game with `tools/mister/Dockerfile`'s
toolchain (Debian bullseye's armhf gcc, for the MiSTer's glibc 2.31), MiSTer_CVS2 with `build-hps.sh`, then
`package.sh`, which writes `cvs2-mister-VERSION.tar.gz` with its setup script.

- The menu entries, `_Other/CVS2 Arcade (Pinedra).mgl`, `CVS2 Arcade USA (Pinedra).mgl` (in a build with
  `CVS2_US`) and `CVS2 Dreamcast (Pinedra).mgl`, load Pinedra's core as "CVS2 Pinedra" (one setname: one
  MiSTer.ini section, one button map). MiSTer.ini's `[CVS2 Pinedra]` has the wrapper, `MiSTer_CVS2`, start the
  game there. Each entry names its version in a `<file>` path (`arcade`, `arcade-0008`, `dc`), which the wrapper
  passes on as `--arcade` or `--dc` (and `CVS2_ARC_VERSION=0008` for the US disc's). When the game ends with 10 +
  a `PICK_` reason (its data missing or unreadable), the wrapper says so on the OSD. It reads the core's video mode
  every 500 ms, as MiSTer's own main does, which sets up the S-Video and composite colour.
- The picture: each frame's lists are drawn by rd_gl1 and swapped at the core's vblank. `CVS2_GL1` sets its options
  (default `less pool clut`): `clut` has the Pinedra driver make a paletted texture's texels, and `order` has it
  order and cut the translucent list in place of rd_gl1's own sort (slower, and it draws the desert jeep's crate
  behind its door); `CVS2_GL1="less pool"` turns both off. rd_gl1 sorts a triangle at a time where the PVR sorts a
  pixel at a time, so two things differ: the desert jeep's mesh over itself (0.1-0.4% of a fight's pixels) and the
  arcade title's two flame layers, a shade of 8-16 along the flame's top.
- The sound: resampled to 48 kHz and written to `/dev/MrAudio`, the ring the core plays, stretched by up to 0.5% to
  keep three frames there. It is made on a thread of its own on CPU1 at real-time priority (`SCHED_FIFO` 5;
  `CVS2_SNDFIFO=0` for the nice level alone), so the game's sound calls wait for the last frame's sound alone, not
  for the Pinedra driver's thread too: the busiest frames' game time 1.3-2.7 ms less.
- The controls: the wrapper's pads from its shared page (`CVS2_JOY_SHM`), else `/dev/input/event*`: a keyboard as
  the PC's keys, and pads by place, as on the PC. SIGTERM ends the run.
- The log, `games/cvs2/logs/last-run.log` (the run before in `prev-run.log`: a netplay session's, after it), has
  the start's lines and any error, written on a thread of its own since the card is mounted sync. `CVS2_STATS=n`
  adds each part's time a frame every n frames, the memory and rd_gl1's work, and a line for each frame over 50 ms.

`CVS2_ARC_CHD=1` reads the CHD in place, decrypting as the game asks, and makes no image, even with one beside it.
Its loads are slower: at 1000 MHz the start took 7.5 s against 1.1 s from the image, and a fight's stage load 1.8 s
against 55 ms, with the sound running dry.

The test switches are the PC's (`CVS2_FRAMES`, `CVS2_SHOT`, `CVS2_PRESS`, `CVS2_WAV`, `CVS2_SOUND=1`), and
`CVS2_MRAUDIO=0` (the sound made but not played), `CVS2_SNDTHREAD=0` (made on the game's thread), `CVS2_VSYNC=0`
(paced by the clock), `CVS2_FRAMELOG=file` (each frame's parts) and `CVS2_PROF=file` (the CPUs sampled, as address
counts for `nm`).

## Which game it runs

At start-up `cvs2` looks for each version's data, checking that the files are there with the right sizes
(it does not read them through):

- the arcade's: `gdl-0007a.chd` or the US disc's `gdl-0008.chd`, beside `cvs2gd.zip` or `cvs2.zip` (for its PIC,
  `317-5078-com.pic`) or in a `cvs2`, `cvs2mf` or `cvs2gd` folder there, as MAME keeps them; or `SNKGD_SL.BIN`
  (`SNKGD_SL_0008.BIN`);
- the Dreamcast's: the files of the Japanese disc (`1ST_READ.BIN` and the rest), or an image of the disc there,
  read in place through a directory of track 3's ISO 9660 file system kept in memory (`port/dc/dc_image.c`): a
  `.chd` (libchdr), a `.gdi` with its tracks, a `.cue` with its `.bin`s, an `.iso` of track 3 or track 3's
  `.bin` alone.

With one found, that one runs. With both, it asks which to play, once, and keeps the answer in `cvs2.cfg`
(`mode = arcade` or `mode = dc`); `--arcade` or `--dc` picks one for a run. With neither, it says in its window
what each needs and where to put it, and Enter looks again.

With both arcade discs there, `version` in `cvs2.cfg` picks one: `auto` (GDL-0007A), `0007a` or `0008`. F1's
ARCADE DISC sets it from the next start, and `--version` or `CVS2_ARC_VERSION` picks one for a run. Which disc an
image is comes from the date in its header; a build without the US disc's game (`-DCVS2_US=OFF`) says so for one.
The board's country (`nlaGetSystemFlag`'s `Country`, which the game reads at power on) follows the disc, GDL-0007A
Japan and GDL-0008 the USA, unless `country = usa` or `japan` in `cvs2.cfg` (or `CVS2_COUNTRY`) sets it for both,
on every host that runs the arcade (`start.c`, `nl_am.c`). Fightcade's board is Japan's.

Each is looked for in its folder: a `FOLDER` on the command line (the one picked by `--arcade` or `--dc`, or
without either, whichever it holds), else `CVS2_ROM` or `CVS2_DC_DISC`, else `arcade =` or `dc =` in
`cvs2.cfg`, else `roms/cvs2` and `disc`. `cvs2.cfg` is in the executable's folder, and the folders it names, or
the default ones, are relative to that folder too. A folder on the command line or in an environment variable is
relative to the current folder. For example:

    # where each mode's data is, and the mode to start in when both are found
    arcade = D:/games/cvs2
    dc = D:/games/cvs2-disc
    mode = dc

While it runs, F9 switches to the other version, when its data was found too. The switch is a fresh start:
the host's layers and each program are linked as one relocatable whose data lies between two names
(`port/game/span_begin.c`, `span_end.c`), kept as it starts and put back with the board stopped
(`port/sys/restart.c`), so the other version starts exactly as it would from the command line.
