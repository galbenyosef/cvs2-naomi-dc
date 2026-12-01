# OSC output: live fight state

An optional add-on to the SDL front end (PC/Linux): once a game frame it reads
the two fighters and the round state out of the running game's RAM and sends
them over UDP as [OSC](https://opensoundcontrol.stanford.edu/) messages, for
live visuals, lighting, scoreboards and the like. It is a sibling of the CPS2
`cps2recomp` HSF2 OSC output.

It is **off by default** and **changes nothing in `src/`**: it only reads
memory and lives entirely in the port layer, so every program still builds byte
for byte.

## Building

```sh
cmake -G Ninja -B build -DCMAKE_C_COMPILER=gcc -DCVS2_OSC=ON    # MSYS2 mingw32
# Linux (32-bit x86):
cmake -G Ninja -B build-linux -DCMAKE_C_FLAGS=-m32 -DCMAKE_PREFIX_PATH=SDL_PREFIX -DCVS2_OSC=ON
ninja -C build
```

(The port is 32-bit only — see `ports/README.md`. macOS/arm64 cannot build it;
`port/sys` has coroutines for Windows-x86, x86 Linux and 32-bit ARM only.)

## Running

The target address is set by environment variables, default `127.0.0.1:9000`:

| Variable        | Default     | Meaning                              |
|-----------------|-------------|--------------------------------------|
| `CVS2_OSC_HOST` | `127.0.0.1` | where to send the OSC datagrams      |
| `CVS2_OSC_PORT` | `9000`      | UDP port; `0` turns the output off   |

```sh
CVS2_OSC_HOST=192.168.1.50 CVS2_OSC_PORT=9000 build/cvs2 --arcade roms/cvs2
```

## The messages

Sent once per game frame (not while the arcade test program runs).

| Address                | Type | Meaning                                            |
|------------------------|------|----------------------------------------------------|
| `/cvs2/mode`           | s    | `arcade`, `us`, `dc` or `test`                     |
| `/cvs2/active`         | i    | 1 while a program with a fight runs, else 0        |
| `/cvs2/p1/health`      | f    | vitality / vital_max, 0..1                         |
| `/cvs2/p1/vital`       | i    | raw vitality (negative once beaten)                |
| `/cvs2/p1/char`        | i    | character id, 0..47                                |
| `/cvs2/p1/name`        | s    | character name (e.g. `Ryu`)                        |
| `/cvs2/p1/groove`      | i    | 0 C, 1 A, 2 P, 3 S, 4 N, 5 K                       |
| `/cvs2/p1/super`       | i    | super gauge                                        |
| `/cvs2/p1/stun`        | f    | stun_point / stun_max, 0..1                        |
| `/cvs2/p1/guard`       | i    | guard point                                        |
| `/cvs2/p1/rounds`      | i    | rounds won                                         |
| `/cvs2/p1/ko`          | i    | 0 none, 1 beaten, 2 KO, 3 slowdown, 4 voice        |
| `/cvs2/p1/cpu`         | i    | 1 if the computer plays this side                  |
| `/cvs2/p1/active`      | i    | be_flag: 1 while this fighter is in the fight      |
| `/cvs2/p2/...`         |      | the same for player 2                              |
| `/cvs2/time`           | i    | round clock, seconds left                          |
| `/cvs2/round/no`       | i    | round index from 0                                 |
| `/cvs2/round/over`     | i    | the round is over                                  |
| `/cvs2/round/timeover` | i    | the clock ran out                                  |
| `/cvs2/round/winner`   | i    | round winner side 0/1, -1 none                     |
| `/cvs2/round/result`   | i    | 0 KO, 1 both beaten, 2 draw, 3 win on time         |
| `/cvs2/match/type`     | i    | 0 ratio, 1 single, 2 3-on-3                        |

## How it works

This is a static recompilation, so the game's C globals `SYSTEM_WORK sys_work`
and `PLAYER_WORK pl_work[2]` (`src/work.c`) are **host-native objects in cvs2's
own BSS**, not in the mapped game RAM at the SH-4 address the symbol maps list.
Reading a fixed `HOST_RAM(0x0C…)` lands in an unused hole and is always zero —
that was the first version's bug, and it is why the adapter does **not** use the
`symbols*.txt` addresses.

Each program (arcade, US disc, Dreamcast, test) has its own `sys_work`/`pl_work`,
as local symbols, so `port/game/program.c` hands their host addresses to the port
in two `HOST_PROGRAM` fields (`sys_work`, `pl_work`; weak, so a program without
one — the test program has no `pl_work` — gets `NULL`). The adapter reads the
running program's objects straight from `naomi_program()->sys_work` /
`->pl_work`, by byte offset (field offsets from `include/pl_work.h`, struct size
`0x5CC`, and `include/system.h`; it does not include the game's headers, to stay
out of its include chain). A fresh field offset or struct size is the only thing
that must be updated in `port/sdl/osc.c` if the decompilation's layout changes.

Which program is running is asked at run time with `naomi_program()`, so an F9
switch between the game, the US disc's game and the Dreamcast version is
followed. The Dreamcast version needs no address masking any more — its
`sys_work`/`pl_work` are host pointers like the others. The program is told apart
by the `HOST_PROGRAM` fields (`->test` for the arcade test menu, `->team` which
is set only on the Dreamcast program, and `host_arcade.us` for the US disc), not
by the address of a program object. That matters because the release build also
links the Dreamcast-only executable `cvs2dc` (then discards it when packaging),
and that one does not link `arc_program` or `test_program` — naming them in
`osc.c` would break its link.

## Files

- `port/sdl/osc.c`, `port/sdl/osc.h` — the reader and a small UDP OSC writer
- `CMakeLists.txt` — the `CVS2_OSC` option, which adds `osc.c` to the front end
- `port/sdl/main_sdl.c` — three `#ifdef CVS2_OSC` hooks: `osc_init()` before the
  loop, `osc_update()` right after `naomi_run_frame()`, `osc_close()` at the end
- `port/include/naomi_host.h` — the two `HOST_PROGRAM` fields `sys_work`/`pl_work`
- `port/game/program.c` — fills those fields with the program's own objects (weak)

Set `CVS2_OSC_DEBUG=1` to have the adapter print, every ~2 s on stderr, the
chosen mode and the `sys_work`/`pl_work` host pointers with a short hexdump — a
quick check that the running program's objects are found (non-NULL, non-zero).

## Testing the receiver without the game

`tools/osc-sim.py` sends the same 33 messages per frame that the adapter sends,
with the same addresses, OSC types, one-message-per-datagram framing and the
same character name table — but driven by a simulated match (health draining,
supers building, a round clock, KOs, round wins) instead of the game's RAM. It
runs anywhere Python 3 does, including macOS/arm64 where the game itself cannot
be built, so the receiving side (TouchDesigner, Chataigne, the LED matrix) can
be wired up and tested on its own:

```sh
python3 tools/osc-sim.py                                   # 127.0.0.1:9000, us mode
python3 tools/osc-sim.py --p1 Akuma --p2 "M. Bison" --fps 60
python3 tools/osc-sim.py --host 192.168.1.50 --port 9000   # a receiver elsewhere
```

`--mode` (`arcade`/`us`/`dc`/`test`), `--match-type` (0/1/2), `--seed` for a
reproducible match. The categorical fields (groove, ko, round/result,
match/type) use the encodings documented above; the continuous scales
(vital_max, super gauge, guard, stun) are plausible stand-ins, not values read
from a real match, so treat their ranges as illustrative.

## Status

Verified end to end on real hardware: the OSC-enabled build runs on an x86-64
Linux box (Bazzite) against the US disc, and a live match's state — health,
vitality, character/name, groove, super, stun, the round clock and result —
arrives cleanly in an OSC receiver (Chataigne) on another machine over the LAN.
Both `cvs2` and the Dreamcast-only `cvs2dc` build and link with `-DCVS2_OSC=ON`,
so the release AppImage packages. The Dreamcast version reads through the same
host pointers; it has not been exercised in a live DC match yet, but needs no
special handling (no masking).

## Open items

- A live Dreamcast (F9) match has not been sanity-checked yet.
- Possible next steps: an OSC *bundle* per frame instead of one datagram each;
  configurable send rate; a `CVS2_OSC` runtime toggle in the F1 settings screen.
