"""The start of a hunt script: two coins, both players in, light punch tapped through the groove and character
select, the random numbers kept the same in both till the entrances, the frame counters set the same there,
and the trace on from the fight's first frame. Prints it; the moves follow it.

Each side's first member is the character given (by default its first cursor's: Ryu against Kyo); the
others are the cells light punch then lands on beside it.

With HUNT_DC=1 the Dreamcast's: start through the title, the mode menu's versus with its ratio teams, every
character open, and each side's cursor started on its character.

  python -I tools/hunt/menu.py [CHAR1 CHAR2]
"""
import os
import sys

# a place on the arcade's select panel (cursor_point, in pixels) inside each character's cell, as sel_init
# builds the panel (a place off the cells stops the game in point2id)
PLACE = {0: (88, 200), 1: (120, 168), 2: (216, 264), 3: (152, 264), 4: (408, 264), 5: (376, 232), 6: (248, 168),
         7: (344, 200), 8: (280, 200), 9: (120, 232), 10: (248, 104), 11: (344, 264), 12: (312, 232),
         13: (280, 136), 14: (280, 264), 16: (504, 360), 17: (472, 328), 18: (472, 392), 19: (440, 296),
         20: (376, 296), 21: (216, 328), 22: (344, 456), 23: (280, 392), 24: (184, 296), 25: (312, 424),
         26: (280, 328), 27: (248, 360), 28: (248, 296), 29: (312, 360), 30: (312, 296), 32: (312, 168),
         33: (216, 136), 34: (376, 424), 35: (184, 232), 36: (248, 232), 37: (216, 200), 38: (376, 360),
         39: (344, 392), 40: (408, 392), 41: (440, 360), 42: (344, 328), 43: (408, 328), 44: (152, 200),
         47: (184, 168)}


def select_dc(chars=None):
    s = ["# power on to the title", "wait SystemWork+0 1 1", "frames 120",
         "# the random numbers the same in both each frame from here: the menus draw them each frame, and the",
         "# disc's loads take frames the port's don't",
         "keep Krnd1 2 0xc301",
         "# start through the title to the mode menu (task 3, its step 3)",
         "until SystemWork+0 2 0x0303 start -",
         "# every character open, and each side's cursor started on its character",
         "keep SystemWork+0x164 4 0xffffffff", "keep SystemWork+0x168 4 0xffff"]
    if chars:
        s += ["keep SystemWork+0x56 2 0x%04x" % (chars[0] | chars[1] << 8)]
    s += ["# versus (the mode menu's third), its ratio teams, and the mode started (task 2)",
          "until SystemWork+0x46 1 2 left -",
          "until SystemWork+1 1 4 start -",
          "until SystemWork+0 1 2 start -",
          "# the grooves, the characters, their ratios and order: tap until the game scene's entrances",
          "until SystemWork+0 4 0x02020102 lp lp",
          "# the entrances: the random numbers free, the counters the same in both",
          "unkeep", "poke Krnd1 2 0xc301",
          "poke SystemWork+0x18 4 0x10000", "poke SystemWork+0x1c 4 0", "poke SystemWork+0x120 4 0",
          "# the fight: from its first frame a game frame is a new game_timer, and the work dumped each",
          "waitne SystemWork+0x1c 4 0", "timer SystemWork+0x1c", "trace on"]
    return "\n".join(s) + "\n"


def select(chars=None):
    if os.environ.get("HUNT_DC"):
        return select_dc(chars)
    s = ["# power on to the attract", "wait SystemWork+0 1 1", "frames 120",
         "coin", "frames 20", "coin", "frames 20",
         "# the random numbers the same in both each frame from here: the board's loads take frames the port's",
         "# don't, and the game picks the routes, the computer's teams and the stage on the way",
         "keep Krnd1 2 0xc301",
         "hold 4 start -", "frames 30", "hold 4 - start"]
    if chars:
        (x0, y0), (x1, y1) = PLACE[chars[0]], PLACE[chars[1]]
        s += ["# each side's cursor kept on its character till its first member is chosen",
              "wait cursor_point+0 4 96",
              "keep cursor_point+0 4 %d" % x0, "keep cursor_point+4 4 %d" % y0,
              "keep cursor_point+8 4 %d" % x1, "keep cursor_point+12 4 %d" % y1,
              "until SelectWork+6 2 0x0101 lp lp", "unkeep", "keep Krnd1 2 0xc301"]
    s += ["# the grooves, the characters and their order: tap until the game scene's entrances",
          "until SystemWork+0 4 0x02020102 lp lp",
          "# the entrances: the random numbers free, the counters the same in both",
          "unkeep", "poke Krnd1 2 0xc301",
          "poke SystemWork+0x18 4 0x10000", "poke SystemWork+0x1c 4 0", "poke SystemWork+0x120 4 0",
          "# the fight: from its first frame a game frame is a new game_timer, and the work dumped each",
          "waitne SystemWork+0x1c 4 0", "timer SystemWork+0x1c", "trace on"]
    return "\n".join(s) + "\n"


if __name__ == "__main__":
    sys.stdout.write(select([int(c) for c in sys.argv[1:3]] if len(sys.argv) > 2 else None))
