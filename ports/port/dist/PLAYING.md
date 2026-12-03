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
  the scaling, full screen, the arcade disc, the sound limit and output, the arcade's free play or the Dreamcast's
  unlock, and the Dreamcast's language.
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
    desktop. With variable refresh (G-Sync, FreeSync) on, the display follows the game's own frames a second (`rate`);
    without, each frame is shown for the same number of refreshes, the game a hair faster (60.02 at 240 Hz) so none
    is shown longer. `vrr = auto` asks NVIDIA's driver; with another card, set `vrr = off` for a display without
    variable refresh (or with it turned off), `on` for one with.
- F11 or Alt+Enter: full screen on and off, as the kind chosen last (kept as `fullscreen_kind`, so the next start
  too).
- Speed: `rate` in `cvs2.cfg`. The Naomi board runs a little slower than the Dreamcast: `rate = arcade` is the
  board at 31 kHz (59.79 frames a second), `arcade15` at 15 kHz (59.01), `dc` the Dreamcast's 59.94 (the default),
  or give a number from 57 to 61. The sound is made at the same rate, never stretched. With `fullscreen = exclusive`
  and `vrr = on` on a G-Sync or FreeSync display, every frame is shown once, at that rate; a fixed 60 Hz display
  shows one frame twice now and then (`vsync = off` tears instead).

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
start. The board's other countries are there too: `export`, `korea` (the ASIA title screen, and a harder default
difficulty) and `australia`, each playing with the English names and texts. Fightcade's board is a Japanese one, whichever disc. The game keeps its settings for one country, so a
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

### OSC output (`osc`)

`osc = HOST:PORT` (or `osc = HOST`, port 9000) sends the fight's state over the network as OSC, for a scoreboard,
stage lights or visuals on another program or machine: each side's character, vitality, gauges, groove and rounds,
and the clock. It is off by default, and costs nothing while off. OSC.md, in the source, lists the messages.

### Console (Windows)

`console = yes` opens a console beside the game with what it reports: the data it found, the controllers,
and why it stopped if it does. It is off by default. Started from a terminal, the game writes there anyway; to
keep it in a file, `cvs2.exe > log.txt 2>&1` in cmd, or `.\cvs2.exe 2>&1 | Out-File log.txt` in PowerShell.

## Netplay

Two players over a LAN or the internet ([GekkoNet](https://github.com/HeatXD/GekkoNet)), each with their own
player 1 controls, against a PC, a Linux machine, a MiSTer or a New 3DS (3DS.md: delay-based only, and for
friendly games). Both need the same release and the data of the game the
host plays (the arcade disc it chose, or the Dreamcast's). Both start from the game's own defaults, with no saves
read or written, and the host's unlock, free play, country and clock. F1, F2 and F9 are off while playing; Escape
leaves.

Play only with people you trust. The game's code runs as the arcade's did, and while only the other side's inputs
reach it, a relay (below) also keeps your address from them.

**From the game:** F1, then **Netplay**:

- **Host:** the game starts again and waits for the other player, showing your code. Ctrl+C (or Y on a pad)
  copies it; send it to them. On the same network they don't need it.
- **Join on this network:** joins the first game hosted on your network.
- **Join with code or IP:** type or paste (Ctrl+V) the host's code, or an `IP:PORT`, then Enter. On a pad, A puts
  the code together a character at a time with up and down. A code copied before opening the page is filled in.

If a router keeps the joining side out, its screen shows a code of its own: the host pastes it into **Their code**
on their screen, and each router then lets the other in.

**From the command line** (a shortcut, a launcher or a chat bot's link; on Linux, the AppImage in place of `cvs2`):

- `cvs2 --host` (or `--host PORT`) hosts.
- `cvs2 --join CODE`, `cvs2 --join IP:PORT` or `cvs2 --join lan` joins.
- `cvs2 cvs2://join/CODE` opens the Netplay page with the code filled in; the player presses Enter to join. A
  `cvs2://` link handler can hand the game this.

**In `cvs2.cfg`**, for a machine that should always host or join, and for the mode and the delay:

- **On a LAN:** one side sets `net_host = 7000` in `cvs2.cfg` (or starts `cvs2 --host 7000`), the other
  `net_join = lan`. The joining side finds the host on the network by itself.
- **Over the internet, with a code:** the host shows a code such as `600010-302N4H-MASW94` once it has asked a
  STUN server (`stun.l.google.com` unless `net_stun` names another) for its public address. The other player
  sets `net_join = 600010-302N4H-MASW94`. If the host's router doesn't let them in, the joining side shows its own
  code: the host enters it on its screen (or sets `net_peer =` that code and starts again, when its own code is
  new), and each side's router then lets the other in. A code holds your public address and a key that is new
  each time you host: only someone with it can join from the internet. Give it only to the player you mean to
  play, and keep it off a stream. `net_stun = off` asks no server.
- **Over the internet, by address:** the host forwards its UDP port on the router and sets `net_open = on`, which
  lets anyone who finds the port join; the other player sets `net_join = 203.0.113.10:7000`. On a LAN or a VPN
  (Radmin, Hamachi) an address needs neither.
- **Through a relay, so that neither player sees the other's address:** the host sets `net_relay =` a relay's
  address (`relay.example.org:7100`, someone's server running `cvs2-relay`). Its code is then the relay's, and the
  other player joins it as any code. The relay also gets through routers that keep a direct game out.
  To run one on a 64-bit Linux server, take `cvs2-relay-linux-x86_64` from the release page (one file that needs
  nothing else), run it, and open UDP port 7100 and ports 40000-40999 to it (`--help` for other ports and limits).
  The Windows and Linux packages carry one for their own systems too.

Everything after the handshake is encrypted, with keys agreed for the session; a code's key goes into them, so only
someone who has the code can join or listen in. If the two games ever go out of step (a different build, or a
cheat changing one side's memory), the match stops and says so. When it ends, the screen says how often the other
side's input stopped for a tenth of a second or more, the mark of a bad line or a lag switch.

The feel:

- **Rollback** (the default): `net_delay` frames of input delay, and up to `net_prediction` frames (8) played ahead
  of the other side's input, then put right when it comes. `net_delay = auto` (the default) sets the delay from the
  ping: 1 up to a one-way trip of about 45 ms, then a frame more for each 17 ms, up to 5.
- **Delay-based** (`net_mode = delay`): each frame waits for the other side's input, never put right afterwards.
  Its delay is at least what the ping needs.

The two sides play the lower of their settings: if one plays delay-based, both do; the longer delay and the smaller
prediction win; both run at the slower side's frame rate.

**A LAN tournament:** wired, both sides delay-based with a frame of delay (`net_mode = delay`, `net_delay = 1`):
on a wired LAN the inputs come within a few milliseconds, so nothing is ever put right, and a late packet holds both
screens a frame rather than redrawing a moment that both players saw. `net_delay = 0` adds no latency to the
board's own, but makes each frame wait for the other side's input.

## Sound

The game's own sound driver plays it, as on the board. Where loud voices meet the music, the board's mix clips;
F1's SOUND LIMIT, or `sound_limit = on`, keeps the sound within range instead, at once. It is off by default, so
the PC plays the board's mix exactly. To turn the sound off, start the game with `CVS2_SOUND=0` set.

The sound plays on the system's default output. F1's SOUND OUTPUT, or `audio_device =` with an output's name (or a
part of it only that output's name has), plays it on another, at once. Where that output isn't there, won't open
or is unplugged, the default plays (F1 shows N/A) and the log lists the outputs' names or says why (on Windows,
"in use" where another program or the interface's own driver holds it).

On Windows the game takes its output to itself (WASAPI's exclusive mode), for the least delay: about 30 ms from a
frame to its sound, against about 90 ms shared, on one PC. Other programs on that output are silent
while the game holds it, and come back while it is paused (F1) or its window isn't in front. Some interfaces mix
their own driver's ASIO streams beside it (one Native Instruments card stayed exclusive with Voicemeeter playing
through its ASIO), so an ASIO host on the same interface needn't stop it. Where exclusive mode is refused (another
program holds the output exclusively, or the output can't take the game's 44.1 or 48 kHz beside what it already
plays, such as an ASIO stream at another rate) or fails while playing, the output is shared instead and the log
says `Warning: exclusive mode failed, audio may have additional latency`, and why. F1's SOUND MODE shows EXCLUSIVE, SHARED or SHARED (EXCLUSIVE REFUSED), and changes it at once;
`audio_exclusive = off` always shares the output.

## As the arcade

The closest the PC comes to a cabinet, in `cvs2.cfg`:

```
rate = arcade
fullscreen = exclusive
vrr = on
scale = integer
pillars = off
renderer = gpu
resolution = 1
aa = 1
hud = arcade
# your sound card's own output, as F1's SOUND OUTPUT or the log names it, e.g.
audio_device = Output 1/2
audio_exclusive = on
```

- **Speed.** The Naomi board runs a little slower than the Dreamcast. Its own display timings give `arcade`
  (59.79 frames a second) for a cabinet's VGA monitor at 31 kHz and `arcade15` (59.01) for a 15 kHz monitor
  (480i). `dc` (59.94) is the Dreamcast's, and the default.
- **Every frame shown once.** Exclusive full screen with `vrr = on` on a G-Sync or FreeSync display shows each frame
  as it comes, at that rate. A fixed 60 Hz display shows one frame twice now and then.
- **The board's pixels.** `scale = integer` keeps every pixel the same whole size, black round it (`pillars = off`)
  as a cabinet's bezel; `resolution = 1` and `aa = 1` draw
  at the board's 640 by 480 with no smoothing added, the 3D scenes too; `hud = arcade` draws the fighters, effects
  and text in the board's own pixels. `resolution = auto` keeps those and only draws the 3D sharper.
- **The sound on time.** In exclusive mode (`audio_exclusive = on`, the default) a frame's sound plays about 30 ms
  after it, measured by the output's clock; shared, Windows' mixer and buffers
  make it about 90 ms. A virtual device puts another buffer on top: one of Voicemeeter's virtual inputs held 150 ms
  more on one setup, enough to hear the music and voices behind the picture. Pick the card's own output in F1's
  SOUND OUTPUT (or `audio_device`), and check F1's SOUND MODE says EXCLUSIVE. Exclusive mode silences other programs
  on that output while the game holds it. If it is refused, or the log says the output is "in use", another program
  or the card's own driver holds it; where that is an ASIO host (Voicemeeter, say) at another sample rate, set the
  output's format (Windows' Sound settings, the output's Properties, Advanced) to the same rate, such as 44100 Hz.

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
