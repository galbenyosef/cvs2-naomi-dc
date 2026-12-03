# hunt

Plays the same input script in the port and in Flycast (the arcade's GD-ROM), dumps the game's work every
game frame of a fight in both, and reports the first frame each field differs.

- `port/sdl/hunt.c` runs a script in the port (`CVS2_HUNT`), and `hunt.lua` runs it in Flycast 2.7.
  Flycast reads the Lua file only by a relative name from its own folder, with `LuaFileName = hunt.lua`
  in `emu.cfg`. `hunt.py` copies the file there. Flycast knows the set as `cvs2mf`: `cvs2mf.zip` (a copy
  of MAME's `cvs2gd.zip`) beside `cvs2mf/gdl-0007a.chd`, and `naomi.zip`.
- `menu.py` gets both sides to the fight, Ryu's team against Kyo's. It keeps the random numbers
  (`Krnd1`/`Krnd0`) the same in both every frame from the coins to the entrances, since the board's loads
  take frames the port's don't and the game picks the routes and the stage on the way; there it sets the
  frame counters the same, and from the fight's first frame a game frame is a new `game_timer`.
- `fight.py SEED FRAMES [CHAR1 CHAR2]` adds both sides' keys, picked at random, for a fight; the characters
  are each side's first member (menu.py keeps its cursor on the character's cell till it is chosen).
- `roster.py OUT FRAMES [CHAR,CHAR ...]` fights the whole roster in pairs, a line each in `OUT/summary.txt`,
  deleting each pair's traces once compared.

```
python -I tools/hunt/fight.py 1 5000 13 33 > build-hunt/f1/script.txt
python -I tools/hunt/hunt.py build-hunt/f1/script.txt build-hunt/f1
HUNT_WORKS=1 python -I tools/hunt/roster.py build-hunt/roster 5000
```

What it compares, each game frame of the fight, to the bit (floats too, unless `HUNT_TOL`): both fighters'
`PLAYER_WORK`, the random numbers, `SystemWork`'s `game_timer`, and with `HUNT_WORKS` each work list's length
and its works' fields. What it skips:
- pointers (a field declared as one, and a word of a work's own data that points to the same work or into
  the program's data in both);
- what differs as the trace starts, set before both were in step (a select's count, `entry_timer`), listed
  apart;
- nothing else, but expect `obj_mtx` (a work's matrix, only drawn) to differ in its last bits: the board
  turns by fsca's sine table and sums in ftrv, the port by the C library's sines in floats. Whole quarter
  turns are exact in both (`port/nl/nl_xmtr.c`); `HUNT_IGNORE=obj_mtx` leaves it out. Between builds for
  other CPUs, one work's `obj_mtx` holds NaNs as a round starts, written as each CPU writes one (x86 0xFFC00000, ARM and
  MIPS 0x7FC00000; the SH-4 0x7FBFFFFF): only drawn, and left so.

Script ops: `wait`/`waitne ADDR SIZE VALUE`, `until ADDR SIZE VALUE KEYS1 KEYS2` (tapped every 16 frames),
`frames N`, `hold N KEYS1 KEYS2`, `coin`, `poke`/`keep ADDR SIZE VALUE`, `unkeep`, `timer ADDR` (a game
frame is a new value there; the vertical blanks' count till then), `trace on|off`, `quit`. An address is
a number or `name+offset` over the symbols. Keys: `up down left right start`, `lp mp hp lk mk hk` (or `b1`
to `b6`), joined by `+`, `-` for none.

The comparison pairs the fighters' works, and each work list's works in its order (a freed work keeps its
fields, and the pools' slots differ with what came before the trace). Pointers are skipped, and a word that
holds a pointer to the same work or into the program's data in both is the same.

Environment variables:
- `CVS2_DECOMP`: the decomp (symbols, `pl_work.h`).
- `HUNT_EXE`: the port executable; `HUNT_FC`: a folder holding a copy of Flycast; `HUNT_FC_ROM`.
- `HUNT_WORKS=1`: also dumps the 300 effect works and their lists (about 100 MB per 1000 frames).
- `HUNT_IGNORE=field,...`: fields left out; `HUNT_TOL`: floats the same to this fraction (0: to the bit).

A trace without the works is about 2.4 MB per 1000 frames. Delete them after comparing.

## The Dreamcast's

`HUNT_DC=1` plays the Japanese Dreamcast disc instead, in the port (`--dc`, from `HUNT_DC_DISC`: the disc's
image or its files) and in Flycast (`HUNT_FC_DISC`, its `.gdi` or `.chd`, on Flycast's own boot ROM), with
`symbols_dc.txt`'s addresses, the Dreamcast's `PLAYER_WORK` (8 bytes longer from `rank`) and the port's `dc.o`.

- Flycast's `emu.cfg` wants a controller in ports A and B (`device1 = 0`, `device2 = 0`) and no memory card
  (`device1.1 = 10`): the port's test runs have none, so both start from the disc's own settings.
- `menu.py` goes through the title to the mode menu's versus with its ratio teams, keeps every character
  open (`char_enable`) and starts each side's cursor on its character (`start_char`).
- The pad's six buttons are X, Y, L, A, B and R, as the port gives them; `hunt.lua` pulls the triggers for L and R.
- The Lua callback runs at the frame's line 0, while the console's vertical blank interrupt comes at its
  line 260, and the game's frame runs from there: a dump would fall in the middle of a frame. `hunt.lua`
  moves the interrupt to line 0, so each dump falls between two frames, as the port's do.
