# Capcom vs. SNK 2 on the 3DS

The arcade game and the Dreamcast version (*Millionaire Fighting 2001*) in one program, for the New 3DS and, as
the CIA, the original 3DS and 2DS too (a New 3DS also gets its faster CPU). No game data comes with it: you need
MAME's `cvs2mf` set (the arcade's GDL-0007A, Japan) or its `cvs2` set (GDL-0008, the US disc), the Japanese
Dreamcast disc, or any of them together.

It runs on a New 3DS and an Old 3DS. A New 3DS plays both versions at full speed, and an Old 3DS plays both
well. It has been tried mostly as the CIA; if `cvs2.3dsx` fails on your 3DS, use the CIA.

For speed, each frame's drawing lists are made on the second core while the game runs its next frame, so the
picture is shown one frame later than on the PC: the game itself reads the same presses on the same frames.

## Installing

Copy the zip's `sd` folder to the root of the SD card, then install `cvs2.cia` with FBI, or start `cvs2.3dsx`
from the Homebrew Launcher. On an Old 3DS or 2DS use the CIA: there the 3dsx has the memory for the Dreamcast
version only.

Or install the latest release's CIA straight from FBI: Remote Install, Scan QR Code, and scan this. Then make
the folders below for the game's data.

![FBI QR code for the latest cvs2.cia](port/ctr/cia/install-qr.png)

    https://github.com/gibletto/cvs2-naomi-dc/releases/latest/download/cvs2.cia

Sound needs the usual `sdmc:/3ds/dspfirm.cdc`.

## The game's data

    sdmc:/3ds/cvs2/
        cvs2.3dsx
        roms/cvs2/      MAME's gdl-0007a.chd or gdl-0008.chd (or both), and cvs2gd.zip (or cvs2.zip)
        disc/           the Japanese Dreamcast disc: an image of it, or its files
        cvs2.cfg        settings
        cvs2.log        the last run's log

The first start of the arcade decrypts the GD-ROM's game image into one file, `roms/cvs2/SNKGD_SL.BIN` (the US
disc's `SNKGD_SL_0008.BIN`; 159 MB, with a progress bar on the bottom screen), which the game then reads from as
it needs. That happens once for each disc; the CHD and the zip can be deleted after. If it is stopped part way,
the next start decrypts it again. Leave 160 MB free on the SD card for it.

The bottom screen is written in CvS2's own font, read from your files: the Dreamcast disc's `FONT.BIN` once its
files are there, or the arcade's image once it is decrypted. Until one is there, it uses the 3DS's plain 8x8 letters.

For the Dreamcast, put an image of the disc in `disc/` (a `.gdi` with its tracks, a `.cue` with its `.bin`s, a
`.chd`, or track 3 as an `.iso`; so far tried with a `.gdi`), or the disc's files themselves (`1ST_READ.BIN` and
the rest). The first start unpacks an image's files into one file, `disc/CVS2DISC.PAK` (220 MB), which the game
opens once: an Old 3DS's SD card takes 50-130 ms to open each of the disc's files. The image can be deleted after.
Leave room on the SD card for both the image and the pack while it unpacks.

The disc's files already in `disc/` (from an older version, or copied there) are packed the same way once, then
read back and checked: a "ONE-TIME DISC PACK" screen, a few minutes on an Old 3DS. It needs 230 MB free on the
SD card; with less, that start says so and reads the files as they are, and the pack is made at a later start
once there is room. The loose files are kept, and once the pack is made the game reads only it: everything in
`disc/` but `CVS2DISC.PAK` may then be deleted, to free its 210 MB. `CVS2_DISC_PACK=0` in `env.txt` reads the
loose files as they are. If a pack fails for another reason, `disc/CVS2DISC.NO` says why, and it isn't tried
again until that file is deleted.

With both versions there it asks which to play (touch NAOMI or DREAMCAST, or choose with left, right and A) and
keeps the answer in `cvs2.cfg` as `mode =`. With both arcade discs there, GDL-0007A plays; the bottom screen's
SWITCH button, then NAOMI, asks "Which disc?" (GDL-0007A or GDL-0008, B to cancel), keeps the answer as
`version =` and starts the game again on that disc. Each disc keeps its own settings and book-keeping.

## Controls

| Button            |                                   |
|-------------------|-----------------------------------|
| D-pad, Circle Pad | move                              |
| Y X L (or ZL)     | light, medium, heavy punch        |
| B A R (or ZR)     | light, medium, heavy kick         |
| START             | start                             |
| SELECT            | coin                              |
| SELECT + START    | switch to the other version       |
| SELECT + B        | quit                              |

On the Dreamcast, Y X L B A R are its X Y L A B R. The bottom screen's CONTROLS button (the arcade only) puts the
six buttons on others, kept in `cvs2.cfg` as `keys =`.

The bottom screen's TEST button (the arcade only) is the arcade's test button: it opens the arcade's own test
program (input test, game data, the game's settings), whose menu is shown on the bottom screen. Up and down choose
and light punch takes the choice, as the menu says; its EXIT goes back to the game. SERVICE is the arcade's
service button, held while touched.

## Settings

`cvs2.cfg` has one `key = value` a line. The game writes it at its first start with every setting commented out,
each with its default and a note: to change a setting, remove the # at the start of its line and set its value. A
newer version adds the settings it brings to an older file, at its end, and leaves your own lines as they are. The
bottom screen's buttons set the first two:

- `scale = stretch` fills the top screen (NATIVE and STRETCH); the default draws the game 1:1 in the middle, with
  CvS2's diamonds in the bars beside it.
- `wide = on` draws on all 800 of the top screen's columns, the game's 640 one to one; on by default on a New 3DS
  (HI RES and LO RES).
- `pillars = off` leaves those bars black.
- `sound_limit = off` lets the sound clip where loud voices meet the music, as the arcade board's own mix does;
  on by default, which keeps the sound within range.
- `country = usa` or `japan` sets the arcade board's country for both discs; by default (`auto`) GDL-0007A plays
  as Japan (Japanese names and text) and GDL-0008 as the USA. Fightcade's board is Japan's. A change of country
  resets the arcade's settings once.
- `unlock = all` opens every hidden fighter in each game: on the arcade Evil Ryu, Orochi Iori, Shin Akuma and God
  Rugal; on the Dreamcast Shin Akuma, God Rugal, the hidden stages and the options' secrets. The memory card
  keeps only what was really won. `earned`, the default, leaves them to be won.
- `arcade =` and `dc =` set other data folders.

A change to `cvs2.cfg` takes effect when the game next starts.

## Building it

See the 3DS section of `ports/README.md` in the source.
