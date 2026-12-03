# OSC output: the fight's state

The PC, Linux and MiSTer builds can send the fight's state over UDP as [OSC](https://opensoundcontrol.stanford.edu/)
messages, for scoreboards, stage lights, LED displays and visuals (TouchDesigner, Chataigne, Max). It only reads the
game: nothing in the game changes, and it is off until you say where to send it. Contributed by danielhuebert.

## Turning it on

In `cvs2.cfg` (on the MiSTer, `games/cvs2/cvs2.cfg`):

```
osc = scoreboard-pc:9000      # HOST or HOST:PORT (9000 if none); off by default
```

`CVS2_OSC=HOST:PORT` does the same from the environment (`CVS2_OSC_HOST` and `CVS2_OSC_PORT` too). The log says
`osc: sending to ...` when it starts.

The PC, Linux and MiSTer builds have it (`-DCVS2_OSC=OFF` leaves it out); the 3DS and the PSP don't.

## The messages

One OSC bundle a frame, when something in it changed, and once a second otherwise, so a receiver started late
catches up. A bundle is under 1.4 KB, one Ethernet frame.

| Address                | Type | Meaning                                                |
|------------------------|------|--------------------------------------------------------|
| `/cvs2/frame`          | i    | the frame it was sent on                               |
| `/cvs2/mode`           | s    | `arcade`, `us` (the US disc), `dc` or `test`           |
| `/cvs2/active`         | i    | 1 while a game program runs (not the test program)     |
| `/cvs2/p1/health`      | f    | vitality / its most, 0 to 1                            |
| `/cvs2/p1/vital`       | i    | vitality: 14400 full, below 0 once beaten              |
| `/cvs2/p1/char`        | i    | the character, 0 to 47                                 |
| `/cvs2/p1/name`        | s    | its name (`Ryu`)                                       |
| `/cvs2/p1/groove`      | i    | 0 C, 1 A, 2 P, 3 S, 4 N, 5 K                           |
| `/cvs2/p1/super`       | i    | the power gauge                                        |
| `/cvs2/p1/super/max`   | i    | the gauge full, by groove: C 168, A 144, P 192, S 100, N 216, K 72 |
| `/cvs2/p1/super/level` | i    | as the game shows it: C's level and N's stocks (0 to 3); 1 when full in the others |
| `/cvs2/p1/max`         | i    | MAX's frames left (S and N; K's rage, 1080), 0 none    |
| `/cvs2/p1/max/part`    | f    | MAX's part left, 1 to 0, as the gauge drains           |
| `/cvs2/p1/combo`       | i    | the A groove's Original Combo's frames left, 0 none    |
| `/cvs2/p1/combo/part`  | f    | its part left, 1 to 0                                  |
| `/cvs2/p1/stun`        | f    | stun / the stun that dizzies, 0 to 1                   |
| `/cvs2/p1/guard`       | i    | the guard gauge, 48 at most, broken below 0            |
| `/cvs2/p1/rounds`      | i    | rounds won                                             |
| `/cvs2/p1/ko`          | i    | 0, 1 beaten, 2 the KO scored, 3 the slow-down, 4 voice |
| `/cvs2/p1/cpu`         | i    | 1 while the computer plays this side                   |
| `/cvs2/p1/active`      | i    | 1 while this fighter is in the fight                   |
| `/cvs2/p2/...`         |      | the same for player 2                                  |
| `/cvs2/time`           | i    | the clock's seconds left                               |
| `/cvs2/round/no`       | i    | the round, from 0                                      |
| `/cvs2/round/over`     | i    | 1 once the round is over                               |
| `/cvs2/round/timeover` | i    | 1 when the clock ran out                               |
| `/cvs2/round/winner`   | i    | the side that won, 0 or 1, or -1                       |
| `/cvs2/round/result`   | i    | 0 a KO, 1 both beaten, 2 a draw, 3 a win on time       |
| `/cvs2/match/type`     | i    | 0 ratio, 1 single, 2 3-on-3                            |

The players and the round are sent only while `/cvs2/active` is 1.

## How it reads the game

Each game program (the arcade's, the US disc's and the Dreamcast's) is built with `port/game/fight.c`, which copies
the fields above from its own `player_work` and `SystemWork`, compiled with that program's headers. The program hands it
to the host in `HOST_PROGRAM`'s `fight`, and `port/sdl/osc.c` calls the running program's once a frame, after the
game's frame, so an F9 switch is followed. On Linux and the MiSTer a thread of its own sends it, so the game never
waits on the network; on the MiSTer that costs the game's thread 0.02 ms a frame (0.15 ms p99) in a fight. A bundle the
network can't take is dropped.

## Without the game

`tools/osc-sim.py` sends the same bundles from a made-up match, so a receiver can be set up anywhere Python 3 runs:

```sh
python3 tools/osc-sim.py                                   # to 127.0.0.1:9000
python3 tools/osc-sim.py --p1 Akuma --p2 "M. Bison" --fps 60
python3 tools/osc-sim.py --host scoreboard-pc --port 9000
```

`--mode`, `--match-type` (0, 1 or 2) and `--seed` (the same match again) set the rest.
