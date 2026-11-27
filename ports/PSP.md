# Capcom vs. SNK 2 on the PSP

The Dreamcast version (*Millionaire Fighting 2001*), drawn by the PSP's graphics chip. The arcade version needs
32 MB of game RAM, more than the PSP has to spare, so the PSP plays the Dreamcast version only. No game data comes
with it: you need the Japanese Dreamcast disc.

It is made for a PSP-2000, PSP-3000 or PSP Go (all 64 MB) with custom firmware. It plays on a PSP and in the PPSSPP
emulator (set Settings, System, PSP model to PSP-2000/3000). At 222 MHz, the default, the fights run below full
speed; set the CPU clock to 333 in the options (below) and they run at 58-59 fps on a PSP-3000. The game's loads
run in the background while it plays, but the VS screen still pauses on its fade as it starts.

## The game's data

    ms0:/PSP/GAME/CVS2/
        EBOOT.PBP
        disc/           the Japanese Dreamcast disc: an image of it, or its files (1ST_READ.BIN and the rest)
        cvs2.cfg        settings
        env.txt         switches such as CVS2_DISC_PACK=0, one NAME=value a line (optional)
        cvs2.log        the last run's log

The disc goes in `disc/`: a CHD, a GDI with its tracks, a CUE with its BINs, an ISO (or BIN) of track 3, or the
files already extracted. The memory stick takes about 20 ms to open each file, so the game reads the disc from one
file:

- An image (GDI, CUE, ISO) is read where it is.
- Loose files are copied once, at the first start, into `disc/CVS2DISC.PAK` (about 220 MB, roughly a minute, on a
  "ONE-TIME DISC PACK" screen), then read back and checked. It needs 230 MB free on the memory stick; with less,
  that start says so and reads the loose files as they are, and the pack is made at a later start once there is
  room. The loose files are kept; once the pack is made, everything in `disc/` but `CVS2DISC.PAK` may be deleted.
  If the copy fails for another reason, it leaves `disc/CVS2DISC.NO` saying why, and isn't tried again until that
  file is deleted.
- A CHD is unpacked once, at the first start, into that pack.

`CVS2_DISC_PACK=0` in `env.txt` turns the pack off: the game reads the loose files again and ignores a pack that is
there, which can then be deleted. `CVS2_DISC_IN_PLACE=0` unpacks an image rather than reading it in place.

## Controls

| Button               |                                   |
|----------------------|-----------------------------------|
| D-pad, analog stick  | move                              |
| Square Triangle L    | light, medium, heavy punch        |
| Cross Circle R       | light, medium, heavy kick         |
| START                | start                             |
| SELECT + TRIANGLE    | options (the game stops)          |
| SELECT + CROSS       | quit                              |

The buttons are the Dreamcast pad's X Y L A B R, in that order.

## Settings

SELECT + TRIANGLE opens the options over the game: the CPU clock and the screen (4:3 or stretched). START goes back
to the game. They are kept in `cvs2.cfg`, one `key = value` a line. The game writes it at its first start with
every setting commented out, each with its default and a note: to change a setting, remove the # at the start of its
line and set its value. A newer version adds the settings it brings to an older file, at its end, and leaves your
own lines as they are. The settings:

- `clock = 222`, `266` or `333`: the CPU's MHz, the bus at half. 222, the PSP's own speed, is the default. A new
  clock takes effect when the game next starts.
- `scale = stretch` fills the screen; the default keeps 4:3, with CvS2's diamonds in the bars beside it.
- `pillars = off` leaves those bars black.
- `sound_limit = off` lets the sound clip where loud voices meet the music, as the arcade board's own mix does;
  on by default, which keeps the sound within range.
- `unlock = all` (set in the file, when the game next starts) opens Shin Akuma, God Rugal, the hidden stages and
  the options' secrets in each game; the memory card keeps only what was really won. `earned`, the default, leaves
  them to be won.

The options are written in the game's own font, read from the disc's `FONT.BIN`.

## Building it

With pspdev (the decompilation is the folder above, or `-DCVS2_DECOMP=path`):

    psp-cmake -G Ninja -B build-psp
    ninja -C build-psp

makes `build-psp/EBOOT.PBP`, with the game's RAM moved to where the PSP has memory (0x0A000000, the Dreamcast's
16 MB). Its XMB icon and background are made at configure time by `port/tools/art.py`, from
`port/data/art`; its XMB music is `port/psp/SND0.AT3`.
