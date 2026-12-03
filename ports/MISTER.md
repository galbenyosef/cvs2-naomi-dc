# Capcom vs. SNK 2 on the MiSTer

The arcade game and the Dreamcast version, run on the DE10-Nano's ARM and drawn by the Pinedra GPU core. Pinedra
GPU must be installed first (release 20261123 or later, 20261124 for `rate`); it is not part of this package, and
no other core is needed.

- Pinedra GPU: [download and install it](https://www.patreon.com/pinedragpu/posts/pinedra-gpu-for-175129847) as its
  author describes on [Patreon](https://www.patreon.com/pinedragpu).

## Installing

Copy `cvs2-mister-VERSION.tar.gz` and `cvs2_setup.sh` into `/media/fat/Scripts`, then run `cvs2_setup` from the
MiSTer's Scripts menu. It says which Pinedra it found, puts the game's files in place, adds a `[CVS2 Pinedra]`
section to MiSTer.ini (after keeping a dated copy of it, `MiSTer.ini.cvs2-DATE`) and says which game data it
found. Run it again to update from a newer package; `cvs2_setup.sh --uninstall` removes it all except the game's
data and saves.
The menu entries load Pinedra's core, `pinedra/config/Pinedra Collection.rbf`; with a Pinedra from before release
20261122, which called it Pinedra Config, they load that one, and after updating Pinedra, run `cvs2_setup` again.

To update over the network instead, run `cvs2_update` from the Scripts menu: it downloads the latest release's
package from GitHub over HTTPS, checks its SHA-256 and installs it the same way (or says the latest is installed
already). Nothing is changed if the download fails.

Besides that section and the copy, it writes only these:

    /media/fat/MiSTer_CVS2                  the MiSTer main that starts the game on Pinedra's core
    /media/fat/_Other/CVS2 Arcade (Pinedra).mgl      the menu entries
    /media/fat/_Other/CVS2 Arcade USA (Pinedra).mgl
    /media/fat/_Other/CVS2 Dreamcast (Pinedra).mgl
    /media/fat/Scripts/cvs2_setup.sh
    /media/fat/Scripts/cvs2_update.sh
    /media/fat/games/cvs2/                  the game (cvs2-pinedra, bin/), this README, licenses/, logs/

## The game's data

No game data comes with it:

- the arcade: MAME's `cvs2mf` set (GDL-0007A, Japan), its `cvs2` set (GDL-0008, the US disc) or both, the GD-ROM
  `gdl-0007a.chd` or `gdl-0008.chd` with its PIC's zip `cvs2gd.zip` (or `cvs2.zip`), the same for both, in
  `games/cvs2/roms/cvs2`; or the game's image already decrypted, `SNKGD_SL.BIN`. The first start of each disc
  decrypts its CHD into `SNKGD_SL.BIN` (the US disc's `SNKGD_SL_0008.BIN`) beside it (159 MB, about two minutes,
  with a bar on the OSD), so the game reads a plain file from then on;
- the Dreamcast: your own Japanese disc in `games/cvs2/disc`: a `.chd`, a `.gdi` with its tracks, a `.cue` with
  its `.bin`s, an `.iso` of track 3, or its files (`1ST_READ.BIN` and the rest). An image is read as it is.

They can be on a USB drive or a network share instead, in `games/cvs2/roms/cvs2` and `games/cvs2/disc` there, and
each is looked for on the USB drives, then the network shares, then the SD card, as MiSTer's cores look for their
games. The image is made beside the CHD, or on the SD card in `games/cvs2/roms/cvs2` when the CHD's drive is
read-only or full; once it is there, the CHD and the zip are no longer needed. The game itself and its saves stay
on the SD card. `CVS2_ROM=` and `CVS2_DC_DISC=` in `games/cvs2/env.txt` name another folder.

The Dreamcast version plays in English with Derek Pascarella's English translation patch, release 1.2
(https://github.com/DerekPascarella/Capcomvs.SNK2-EnglishPatchDreamcast/releases/tag/1.2): put its `.dcp` in
`games/cvs2/disc` beside the disc (not a patched disc). The MiSTer has no menu to ask in, so the `.dcp` there is
taken as the request: the next Dreamcast start installs it without asking (a few seconds, with a bar on the OSD)
into `CVS2ENG.PAK` there, says so in `games/cvs2/logs/last-run.log`, and plays in English from then on
(`language = en` in `games/cvs2/cvs2.cfg`). `language = ja` there goes back to Japanese, the disc unchanged; the
`.dcp` can be removed once it is installed. The disc's folder must be writable for the install.

In the menu, under _Other, "CVS2 Arcade (Pinedra)" starts the arcade game, "CVS2 Arcade USA (Pinedra)" the US
disc's (`gdl-0008.chd`, whatever `cvs2.cfg` says) and "CVS2 Dreamcast (Pinedra)" the Dreamcast version. With both
arcade discs there, "CVS2 Arcade" plays GDL-0007A unless `version = 0008` in `games/cvs2/cvs2.cfg`. Each disc
keeps its own saves. Each plays as its board did: GDL-0007A as Japan (the fighters' Japanese names and text),
GDL-0008 as the USA. `country = usa` or `country = japan` in `games/cvs2/cvs2.cfg` sets the country for both
(Fightcade's board is Japan's); a change of country resets the arcade's settings once. If what one needs is missing, it says so on the screen and goes back to the menu
(`games/cvs2/logs/last-run.log` has the details).

## Controls

Set the buttons once in the OSD (System, Define joystick buttons), as for any core. It asks for the game's own
buttons, in the game's order: LP, MP, HP, LK, MK, HK (light, medium and heavy punch, then kick), Coin, Start, Test
and Service, then HP2 and HK2, a second heavy punch and kick for an eight-button stick or pad (L2 and R2, say).
Test opens the arcade's own test program.

A pad not set up yet plays as the cabinet, Y X L over B A R:

| Button      |                            |
|-------------|----------------------------|
| D-pad       | move                       |
| Y, X, L     | light, medium, heavy punch |
| B, A, R     | light, medium, heavy kick  |
| Select      | coin                       |
| Start       | start                      |

Test, Service, HP2 and HK2 are on no button until they are set. The first pad is player 1's, the second player 2's.

The maps are kept in `config/inputs` as `CVS2 Buttons_input_*.map`. A map by Pinedra's names (A B X Y L R Select
Start L2 R2 L3 R3), from an older version of this game or another Pinedra entry's `NAME_input_*.map` copied as
`CVS2 Pinedra_input_*.map`, is copied to the game's buttons at the next start (L2 becomes HP2, R2 HK2, L3 Test and
R3 Service); the old map is left as it is.
The arcade's test program (the game's settings, its book-keeping and the board's tests) is played with player 1's
controls, as on the cabinet; its EXIT goes back to the game. The Dreamcast version has its own options.

## The OSD

F12 (or the pad's OSD button) opens it. The analog video settings are Pinedra's own, set once for every game in
Pinedra Collection under Settings, Display (release 20261122 or later; the OSD says so): the analog output (31 kHz
480p or 15 kHz), interlaced or progressive at 15 kHz, 60 or 50 Hz (the game is made for 60), and which output the
frame rate follows. For a 15 kHz CRT, `PND_240P=1` in `games/cvs2/env.txt` draws the game in 240 lines, shown
without interlace (`PND_240P=0` off). The game's own settings are in its options or the arcade's test program, and
kept in `games/cvs2`. The game writes `games/cvs2/cvs2.cfg` at its first start with every setting commented out, each
with its default and a note: to change a setting, remove the # at the start of its line and set its value. An older
file gets the settings it doesn't name added at its end, its own lines left as they are. `sound_limit = off` there
lets the sound clip where loud voices meet the music, as the arcade board's own mix does; it is on by default, which
keeps the sound within range.
`unlock = all` there opens every hidden fighter in each game, from the next start: on the arcade Evil Ryu, Orochi
Iori, Shin Akuma and God Rugal; on the Dreamcast Shin Akuma, God Rugal, the hidden stages and the options'
secrets. The memory card keeps only what was really won.
`osc = HOST:PORT` there sends the fight's state over the network as OSC, for a scoreboard or stage lights on another
machine (OSC.md, in the source, lists the messages); it is off by default. The sending is done on a thread of its own,
so the game's frame doesn't wait for it.

The game runs at 59.94 frames a second, the TV's refresh set to match. `rate` in `games/cvs2/cvs2.cfg` sets
another: `arcade` (59.79, the arcade board at 31 kHz), `arcade15` (59.01, at 15 kHz) or 57 to 61. The analog
output scans at it. With vsync, though, the game waits for the MiSTer's HDMI timing, made even with no HDMI cable,
which stays at MiSTer.ini's `video_mode` unless `vsync_adjust=1` or `2` there has it follow the game. Without that,
a CRT scans at the rate while the game runs at HDMI's, a frame dropped now and then. `vrr = on`, for a FreeSync TV
on HDMI, shows each frame as it comes, the game paced by its own clock; `vsync = off` paces it so without variable
refresh.

Started from Pinedra Collection (release 20261128 or later), the rate is the game's Frame rate in its settings
there: 59.79 Hz (Arcade 31kHz, the arcade's default there), 59.01 Hz (Arcade 15kHz) or 59.94 Hz (the Dreamcast's).
Pinedra Collection writes it into `games/cvs2/cvs2.cfg` (and `PND_HZ` into `games/cvs2/env.txt`) at each start,
over the `rate` line there; the cfg's own `rate` counts only for the menu entries under _Other. The other settings
below stay the cfg's.

As the arcade, in `games/cvs2/cvs2.cfg`:

```
rate = arcade
vsync = off
sound_limit = off
```

- **Speed.** `arcade` (59.79) is the board on a cabinet's VGA monitor at 31 kHz: Display's 31 kHz 480p. `arcade15`
  (59.01) is the board at 15 kHz, which draws 480 lines interlaced: Display's 15 kHz, interlaced, with 240p off
  (240p is a common choice on a CRT, but not what the board drew). The game asks Pinedra for its rate on the analog
  output (release 20261124 or later, GPU core 1.4.0; before it the game keeps the rate and the CRT stays near 60).
  `games/cvs2/logs/last-run.log` then says `pinedra: the analog output at 59.0050 a second for 59.0133 asked`.
  From Pinedra Collection, choose the same rate as its Frame rate: 59.79 Hz or 59.01 Hz.
- **Pacing.** `vsync = off` paces the game by its own clock at the rate, as the CRT scans. Or keep vsync and lock
  the game to the scan itself: `vsync_adjust=1` under `[CVS2 Pinedra]` in MiSTer.ini, which also has HDMI follow
  the rate. On a FreeSync TV on HDMI, `vrr = on` instead.
- **The sound.** `sound_limit = off` plays the board's own mix, clipping where it clips. The MiSTer's sound is on time
  as it is.

A TV with only S-Video or composite: `vga_mode=svideo` or `vga_mode=cvbs` in MiSTer.ini (with `vga_scaler=0`), and
15 kHz in Pinedra Collection's Display settings. Pinedra's core makes the colour.

MiSTer.ini's `spd_quirk` (1 to 3, for a board whose HDMI chip makes the OSD or the core lag) holds in the game too,
under `[MiSTer]` or `[CVS2 Pinedra]`; `games/cvs2/logs/wrapper.log` says `spd_quirk=N` when it's set. It's off
unless you set it: 3 is safe without Direct Video and a scaler made for the MiSTer.

## Netplay

Two players over a LAN or the internet, against another MiSTer or a PC on the same release. F12, then the game's
page:

- **Host a game:** the game starts again and waits (UDP port 7000); the page shows your code to give the other player.
- **Join on this network:** joins the first game hosted on your network.
- **Join with a code:** the host's code, put together a character at a time.
- **Mode** and **Input delay:** delay-based with 1 frame (the default) is best on a wired LAN; rollback suits the
  internet.

Both players start a new game with the host's game and settings, and no saves are read or written. The game comes
back when the session ends. The settings are kept in `games/cvs2/netplay.txt`. Everything after the handshake is
encrypted, and only someone with your code can join from the internet.

## The ARM's clock

While the game runs, the Pinedra driver holds the DE10-Nano's ARM at 1000 MHz and puts back the clock it found when
the game ends. At 1000 MHz the arcade's attract, select and fights keep 60 frames a second (a fight 59.9, its stage's
load about 55 ms); at the MiSTer's own 800 MHz a fight runs at about 57. A board that doesn't take 1000 MHz (the
game hangs or the MiSTer stops answering): `PND_CPU_MHZ=800` in `games/cvs2/env.txt`.

## Quitting

Hold Start and Coin for two seconds: the game ends and the MiSTer's menu comes back. Or choose Core in the
OSD's System page and load another.

## Licences

The game's port is under the licence in `licenses/LICENSE.txt`. MiSTer_CVS2 is built from Main_MiSTer and is under
the GNU AGPL 3.0; its source is in `licenses/MiSTer_CVS2`. Pinedra GPU is © its author and is not included.
Netplay uses GekkoNet, zpp_bits and Monocypher, whose licences are beside it in `licenses`.
