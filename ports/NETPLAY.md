# Netplay

How the netplay works, for anyone reading or changing it. How to play is in `port/dist/PLAYING.md`.

## An example

One player hosts, the other joins with the host's code:

```
cvs2 --host
cvs2 --join 600010-302N4H-MASW94
```

1. The host asks a STUN server which address and port the internet sees for its game socket. That, and a random
   key new each time, make its code.
2. The joining side reads the address from the code and sends a hello: its settings, a public key, and a tag made
   with the code's key.
3. The host checks the tag and answers with a welcome and a cookie. It keeps nothing until a ready brings the
   cookie back, then sends go.
4. Both sides now share keys that only they have. Each game starts again from the same defaults, with the host's
   game (the arcade disc, or the Dreamcast), and every packet from then on is encrypted.

On a LAN, `--join lan` finds the host by broadcast, with no code. A host can also go through a relay
(`net_relay`), so that neither player sees the other's address.

## Where it lives

- `port/net/net_play.c`: the session, on [GekkoNet](https://github.com/HeatXD/GekkoNet) (in `port/ext/gekkonet`;
  `VERSION.txt` lists the local changes). The handshake, the two modes, the LAN search, the codes and the checks.
- `port/net/net_udp.c`: the UDP socket and LAN broadcasts.
- `port/net/net_code.c`: room codes and STUN messages, with no I/O (`test_net_code.c` tests and fuzzes them).
- `port/net/net_relay.c`: a host's packets through a relay. `port/relay/cvs2_relay.c` is the relay itself, and
  `net_relay.h` describes its protocol.
- `port/ext/monocypher`: [Monocypher](https://monocypher.org), for the keys and encryption.
- `port/naomi/naomi_state.c`, `state_undo.c`, `state_syms.c` and `port/sys/state_watch.c`: saving and loading the
  game's state for rollback, and the checksum both sides compare.
- The front ends: `port/sdl/netplay.c` and `netmenu_sdl.c` (Windows, Linux), `port/mister/mister_net.c` with the
  wrapper's Netplay page, and `port/ctr/ctr_net.c` with `ctr_netmenu.c`'s Netplay page (the 3DS, delay-based only).
  Each fills in a `NET_FRONT`: its clock, the connecting screen, and whether it can roll back. A delay-based front
  can play several sessions in a run: `net_close` lets one go, and the game is started again after it.

## Rollback and delay-based

| | Rollback | Delay-based |
|---|---|---|
| How | predicts the other side's input and puts frames right when it arrives | each frame waits for the other side's input |
| Delay | from the ping (`net_delay = auto`) | the same |
| State | saved where a rollback can come back to, only what changed | never saved |
| Checksum | every 16th frame, made over the 16 after it | a running sum each frame, compared every 16th |

The two sides agree on the lower of their settings: if either asks for delay-based, both play it. They also need
the same release (the game's code, `port/tools/game_id.py`) and the same game data.

The two sides play at the slower one's rate. A PC takes it; a MiSTer's or a 3DS's display runs at its own fixed
rate, so a faster one leaves frames out (`net_step`): from three quarters of a frame ahead, or in delay-based play
from half a frame short of the delay, nearer which the other side's input is in time and a frame left out would
only show. Delay-based, a side whose fixed rate is faster than the agreed one leaves its share of frames out evenly
whatever the gap (the 3DS leaves out no others, as it reads the other side's frames a frame and more late and its
count of frames ahead runs high), and plays a frame more of delay, as its frames meet the other side's at any point.

Both sides must run every frame the same way. So denormals are flushed to zero (as on the SH-4), there are no fused
multiply-adds, and the checksum reads the program's own pointers by what they point to and a NaN without its sign
(x86 and ARM make it with different signs), so that the same state sums the same on every machine. The game's
timers count each frame at the rate both sides agreed, not at a side's own measured one. The sound runs beside the game, on a thread of its own on some machines, and may be off:
what the game reads back from the sound library (a pack's volume, a load's result) is kept from its own calls, never
read from the sound CPU. What the game asks of the music (a stream set, started, stopped, its volume; on the
Dreamcast the ADX file, its pause and volume) and which packs it has loaded are in its state. A frame run again
only asks: the sound CPU and the players aren't put back by a load, so before the next frame that isn't run again
they are made to do what the state asks where it differs. A song that only the corrected frames start starts then,
a few frames late; one already heard isn't started again. The effects a frame run again asks for aren't played.

The state is the game's RAM (main, sound and video) and the port's own: about 410 KB on the arcade and 540 KB on the
Dreamcast. A save copies only the pages written since the last one (an undo log over write-protected pages), so it
costs about 0.1 ms on a PC, a load 0.2-0.3 ms and a frame run again under 0.1 ms. A session rolls back only to the
frame before one played on a guess at the other side's input, so a frame's state is kept at the next frame's start,
and only when that one's input is a guess (GekkoNet's advance event says so); with the input there in time, most
frames keep none. Every 16th frame is kept, for its checksum: the pages changed since the last are listed then, and
hashed a share at each of the next 15 frames from the bytes as they were (the undo log's copies of the pages written
since), and the 16th frame after hands its sum to the session to compare. On the MiSTer, a kept frame's mark (the
pages made read-only again, the hot ones copied) is made in the swap's wait for the vblank, when the frame's own work is
done and before its save, unless a disc read is in flight: no other thread writes the kept memory (main RAM, the
game's data, the texture tables) but the Dreamcast's disc reader.

## Safety

- Nothing from the network is loaded as state or handed to the game's code. A peer sends only checked handshake
  fields, inputs (masked to a player's buttons) and checksums. Saves are never read, written or sent.
- Over the internet, a hello must carry the code's key, and the host checks it first, so a scan learns nothing.
  A LAN or VPN join needs no key.
- The host keeps nothing for a hello, so faked hellos can't hold the game.
- Each run makes new X25519 keys. Every packet after the start is sealed with XChaCha20-Poly1305, and forged,
  damaged or repeated packets are dropped.
- No answer to a stranger is bigger than the question, and answers are rate-limited.
- If the two games ever differ, the match ends and says so. Holds of the other side's input of 0.1 s or more are
  counted and shown at the end.
- A session that doesn't start within a minute, or goes quiet for 10 seconds, ends.

The game's code runs natively, so a peer that could steer the game's pointers could write the host's memory. Only
inputs reach it, but play only with people you trust, and prefer a relay, which keeps your address from them.

## Finding each other

- **LAN:** the joining side broadcasts on the host's port (7000), and a host waiting for a player answers.
- **Code:** 18 characters holding the host's internet address, port and key. Most routers only let the joining
  side in once the host has sent to it, so the joining side shows a code of its own, which the host can enter.
- **Address:** `IP:PORT`, on a LAN or VPN, or over the internet to a forwarded port with `net_open = on`.
- **Relay:** `cvs2-relay` on any server gives each host a port of its own, which goes in the host's code, and
  passes packets both ways. It keeps nothing for a request until the host has shown its address is real, needs a
  secret for anything the host asks, and locks the port to the second player once they are in. Senders the host
  hasn't answered share one small rate and are the first to lose their place, so a flood can't swamp the host or
  push out the player it is talking to. It logs no addresses. `tools/linux/relay.sh` builds it as one static file
  for a 64-bit Linux server.

## Testing

Two copies on one machine, each in a folder of its own with its own `cvs2.cfg`:

```
cvs2 --host 7124
cvs2 --join 127.0.0.1:7124
```

- `CVS2_NET_LAG=ms,jitter,loss`: a bad line.
- `CVS2_NET_CUT=every,for`: a lag switch, sending nothing for `for` ms every `every` ms.
- `CVS2_NET_HOLD=frame,frames`: nothing sent from that frame for that many (under 15), so that the other side rolls
  back over it.
- `CVS2_NET_MODE=delay`: delay-based play.
- `CVS2_NET_DELAY_FIXED=1`: delay-based play's delay as set, not raised from the ping.
- `CVS2_NET_SUMS=N`: the checksum compared each Nth frame, not each 16th (set alike on both sides).
- `CVS2_NET_SAVE_ALL=1`: every frame's state kept, not only those a rollback can come back to.
- `CVS2_NET_SAVES_CHECK=1`: a load that finds no state kept stops the program, for the gate (`net_saves.sh`); so does
  a kept frame's save that finds the memory changed since its mark made ahead (`net_mister.sh`, `fc_mister.sh`).
- `CVS2_NET_AHEAD=0`: on the MiSTer, a kept frame's mark made at its save, not ahead in the swap's wait.
- `CVS2_NET_SOCK_THREAD=1` (Linux; `CVS2_NET_SOCK_CPU=N` places it, CPU1 on the MiSTer): the socket's sends and
  reads on a thread of their own. A send queues the sealed datagram and the thread sends the queue in order; it
  reads each datagram as it comes, into a queue the session's reads take from. GekkoNet stays on the game's thread.
  Off on the MiSTer: there the thread shares CPU1 with the driver's and waits behind it, so it cut the game's
  send time but doubled the ping and made more frames slow. On by default on a New 3DS, on core 2
  (`CVS2_NET_SOCK_THREAD=0` turns it off, `CVS2_NET_SOCK_CORE=N` places it; an Old 3DS keeps the game's thread
  unless given a core, and refuses netplay unless `CVS2_NET_O3DS=1`): each soc:U call waits for the system's
  socket service. The thread waits 2 ms at most (`CVS2_NET_SOCK_WAIT=ms`) for a send, sends the queue, then reads
  until none is left; not in a `poll()` with a timeout, which would hold a send queued meanwhile till its end.
- run.log's "the socket's calls a frame" line: sendto, recvfrom and poll calls a frame (a read that finds none
  counts), and on a thread, its time in the sends and reads.
- `CVS2_NET_POLL_THREAD=1` (Linux; `CVS2_NET_POLL_CPU=N` places it): the polls between frames on a thread of their
  own. The game's thread holds the session's lock for its own calls, except while a frame runs.
- run.log's "a frame's packets" line: the socket's sends and reads and the crypto, a frame.
- `CVS2_NET_TEST_UNKEPT=frame`: no state kept from there on but the checked frames', so that a load finding none
  ends the match with its message.
- `CVS2_STATE_LATER_CHECK=1`: each checksum made over the frames after also made whole at its frame, to compare.
- `CVS2_NET_STRESS=N`: each frame rolled back N frames and run again, with the checksums compared.
- `CVS2_NET_TEST_DESYNC=frame`: this side alone holds left for 30 frames from there, to check that the match ends.
- `CVS2_NET_RELAY=ip:port`: host through a relay.
- `CVS2_NET_LOG=file`: each side's checksums, to compare.
- `CVS2_STATE_SUMS=file` with `CVS2_STATE_SUMS_AT=frame`: each piece's sum from that frame, to find what differs;
  `CVS2_STATE_DUMP=frame,...`: the state's bytes as those frames are saved.

The gates (MAINTAINING.md): `tools/maint/state_gate.sh` (save, load and run again, with the checksums compared),
`tools/maint/fc_netpair.sh` (a Fightcade match played by two sides, each trace against Flycast's),
`test_net_code` (the codes and STUN messages, fuzzed), `tools/maint/net_attack.sh` (a pair on a hostile network,
with the sanitizers on netplay's code), `tools/maint/net_sound.sh` (pairs with one side's sound off and the other's
stalled at random, and the sound of frames run again) and `tools/maint/net_mister.sh` (the MiSTer build under
qemu-user against the PC's).
