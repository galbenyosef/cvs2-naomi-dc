# tools/fcreplay

Real Fightcade matches played again in the port: every fighter compared with Flycast Dojo's RAM on every game
frame of every round.

1. `fclist.py OUT.json`: a page or two of Fightcade's replay list for the game. The site wants the browser's
   Cloudflare clearance: `FCR_AUTH` names a folder that holds `fc_cookie.txt` (`cf_clearance=...`) and
   `fc_useragent.txt` (the user agent of the browser the cookie is bound to). Both are read when the script
   runs and sent to fightcade.com only. They are never printed, and never belong in the repo.
2. `fcspec.py QUARK OUT`: one replay, fetched the way Dojo spectates one from Fightcade's server (a Dojo 6
   stream). `flyreplay.py` reads it and prints its header without the names. With a second path it writes the
   replay's input as a Dojo 7 `.flyreplay`.
3. `fcrun.py STREAM OUTDIR`: Dojo 6 (`FCR_FC`, built with `core/dojo/scrd_dump.cpp`) spectates the stream from
   a local server, as under Fightcade. Each frame's RAM from the program's data to its works (`scrd.py`'s
   `FROM` and `SIZE`) goes into `OUTDIR/game_N.scrd`. A `.flyreplay` plays in Dojo 7's replay mode instead.
   `mkreplay.py` makes made-up ones from power on (`--set=cvs2mf`), for testing without Fightcade.
4. `fcstat.py SCRDDIR OUTDIR`: each match plays again in the fcr build (`-DCVS2_FMAC=OFF`: Dojo's dynarec
   rounds an fmac's product and its sum separately), as the US program (`FCR_VERSION=0008`, the default; `0007a`
   for made-up replays) in free play, since a side may join mid-fight with coins the replay doesn't show. The
   port runs from power on through a select. Flycast's
   teams, grooves and stage are kept there until the fights start. Each round starts from Flycast's work as
   the round's works are made (`r_no_4` 2):
   - both fighters, the system's work and the switches;
   - the camera, the fog, the effects' and shots' pools and their lists;
   - the statics that point into them (`holders`);
   - the random numbers.

   Pointers are turned into the port's by symbol (`syms.py`: the decomp's `build/cvs2us.map` and
   `symbols_us.txt`, or `cvs2.map` and `symbols.txt` for 0007A, and the port's `us.o` or `arc.o` and
   executable). From that start, each game frame gets both
   players' switches as Flycast's game read them (`Psw.new`). A round stops at its first frame where a
   fighter field, the timers, the random numbers or the switches differ.

   Not compared:
   - the select's and the arcade's records (score, ranks, routes);
   - the model matrices, which are only drawn.

5. `fcstat.py SCRDDIR OUT --match=N --write=FILE`: the match's script written to `FILE`, not run: a replay to
   watch. Its `sym` lines hold the executable's addresses, and so do its pokes, so a script fits only the build
   it was made from. For the MiSTer's ARM build, run it in the `cvs2-mister-gcc` image with
   `--exe=build-mister/cvs2`, `FCR_BUILD=build-mister` and `FCR_NM=arm-linux-gnueabihf-nm` (the build's code is
   Thumb's, so its routine pointers are odd). Played with `CVS2_HUNT=FILE` and `CVS2_FREEPLAY=1` outside a test
   run, the game paces it and plays its sound, and the keys and pads play on after it.

Replays and their lists hold players' names (the stream's header, the list's rows), and the SCRD archives are
the game's RAM. All of them stay outside the repo, and out of commits and reports. Name a replay by its quark's
last digits.
