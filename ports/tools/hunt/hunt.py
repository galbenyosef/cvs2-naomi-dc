"""Run one input script in the port and in Flycast (the arcade's GD-ROM, or with HUNT_DC=1 the Dreamcast's
disc), dump the game's work each game frame in both, and show where the fighters first differ.

  python -I tools/hunt/hunt.py SCRIPT OUTDIR [--port-only] [--fc-only] [--compare-only]
"""
import os
import re
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
DECOMP = os.environ.get("CVS2_DECOMP", os.path.dirname(ROOT))
EXE = os.path.abspath(os.environ.get("HUNT_EXE", os.path.join(ROOT, "build-pc", "cvs2.exe")))
FC = os.environ.get("HUNT_FC", os.path.join(ROOT, "build", "fc"))
# Flycast knows the set as cvs2mf: cvs2mf.zip (the PICs) beside cvs2mf/gdl-0007a.chd, and naomi.zip
FC_ROM = os.environ.get("HUNT_FC_ROM", os.path.join(FC, "roms", "cvs2mf.zip"))
PORT_ROM = os.environ.get("HUNT_PORT_ROM", os.path.join(DECOMP, "roms"))
# the Dreamcast's: the disc as the port reads it (its image or its files), and its image for Flycast (a .gdi or .chd)
DC = bool(os.environ.get("HUNT_DC"))
DC_DISC = os.environ.get("HUNT_DC_DISC", os.path.join(DECOMP, "disc"))
FC_DISC = os.environ.get("HUNT_FC_DISC", DC_DISC)
NM = "C:/msys64/mingw32/bin/nm.exe"
NAMES = ["player_work", "SystemWork", "Psw", "SelectWork", "cursor_point", "work_buff", "free_top", "Krnd1"]
PLW = 0x5D4 if DC else 0x5CC     # a PLAYER_WORK (the Dreamcast's RANK_DATA 8 bytes longer)
RANK = 0x56C                # and its rank, which the Dreamcast's moves the fields after
FIGHTERS = 2                # player_work[2]: a side's team plays in its one work
WORKS, WORK = 300, 0x144    # the effects' pool, work_buff[WORK_MAX] of WORK_SIZE
DUMP = [("player_work", PLW * FIGHTERS), ("SystemWork", 0x200), ("Psw", 0x50), ("Krnd1", 4)]
if os.environ.get("HUNT_WORKS"):
    DUMP += [("work_buff", WORK * WORKS), ("free_top", 0x70)]     # the pool, and its lists: free_top to free_cnt
KINDS = 10                  # Work_chain_top[10], after free_top and free_end
SYS = {"system_timer": 0x18, "game_timer": 0x1C, "stage_timer": 0x120}


def naomi_syms():
    """The board's addresses: the arcade's program, or the Dreamcast's."""
    syms = {"Krnd1": 0x8C283808 if DC else 0x0C1D41FC}    # o_sub1.c's static, Krnd0 after it (Rnd's pool)
    for line in open(os.path.join(DECOMP, "symbols_dc.txt" if DC else "symbols.txt")):
        p = line.split("#")[0].split()
        if len(p) >= 2 and p[1] in NAMES and p[1] not in syms:
            syms[p[1]] = int(p[0], 16)
    return syms


def port_syms(exe=None, nm=NM):
    """The game program's copies: the executable has the test program's too (and the other version's), told
    apart by their distances from SystemWork in the program's object, arc.o or dc.o."""
    def table(path):
        t = {}
        for line in subprocess.run([nm, path], capture_output=True, text=True).stdout.splitlines():
            p = line.split()
            if len(p) == 3 and p[2].lstrip("_") in NAMES:
                t.setdefault(p[2].lstrip("_"), []).append(int(p[0], 16))
        return t
    exe = exe or EXE
    arc_o = os.path.join(os.path.dirname(os.path.abspath(exe)), "dc.o" if DC else "arc.o")  # the exe's own build
    arc, exe = table(arc_o), table(exe)
    for base in exe["SystemWork"]:
        syms = {}
        for n in NAMES:
            want = base + arc[n][0] - arc["SystemWork"][0]
            if want in exe.get(n, []):
                syms[n] = want
        if len(syms) == len(NAMES):
            return syms
    sys.exit("port: the game's symbols not found")


def env_for(syms, script, trace):
    e = dict(os.environ)
    e["CVS2_HUNT"] = script
    e["CVS2_HUNT_SYMS"] = ",".join("%s=0x%X" % kv for kv in syms.items())
    e["CVS2_HUNT_DUMP"] = ",".join("%s:0x%X" % d for d in DUMP)
    e["CVS2_HUNT_TRACE"] = trace
    if DC:
        e["CVS2_HUNT_DC"] = "1"
    return e


def run_port(script, out, exe=None, sub="port"):
    script, out = os.path.abspath(script), os.path.abspath(out)
    exe = exe or EXE
    syms = port_syms(exe)
    work = os.path.join(out, sub)
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)
    e = env_for(syms, script, os.path.join(work, "trace.bin"))
    e.update(CVS2_FRAMES=os.environ.get("HUNT_FRAMES", "30000"), CVS2_CLOCK="946684800", SDL_VIDEODRIVER="offscreen",
             CVS2_ROM=PORT_ROM, CVS2_DC_DISC=DC_DISC, PATH="C:/msys64/mingw32/bin;" + e.get("PATH", ""))
    if os.environ.get("HUNT_SHOT"):
        e["CVS2_SHOT"] = os.environ["HUNT_SHOT"]
    with open(os.path.join(work, "run.log"), "w") as log:
        r = subprocess.run([exe, "--dc" if DC else "--arcade"], cwd=work, env=e, stdout=log, stderr=subprocess.STDOUT, timeout=1800)
    print("port: exit", r.returncode)


def run_fc(script, out, fc=None):
    fc = os.path.abspath(fc or FC)
    script, out = os.path.abspath(script), os.path.abspath(out)
    work = os.path.join(out, "fc")
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)
    data = os.path.join(fc, "data")
    for f in os.listdir(data):       # the set's saved EEPROM and NVRAM, or the disc's memory card: each run from none
        if f.startswith("T1249M" if DC else "cvs2mf"):
            os.remove(os.path.join(data, f))
    cfg = open(os.path.join(fc, "emu.cfg")).read()
    cfg = re.sub(r"LuaFileName = .*", "LuaFileName = hunt.lua", cfg)
    shutil.copy(os.path.join(HERE, "hunt.lua"), os.path.join(fc, "hunt_full.lua"))
    open(os.path.join(fc, "hunt.lua"), "w").write(
        'local ok, err = pcall(dofile, "hunt_full.lua")\n'
        'if not ok then local f = io.open("hunt_lua_err.txt", "w") f:write(tostring(err)) f:close() os.exit(1) end\n')
    open(os.path.join(fc, "emu.cfg"), "w").write(cfg)
    e = env_for(naomi_syms(), script, os.path.join(work, "trace.bin"))
    e["CVS2_HUNT_MAXVBL"] = os.environ.get("HUNT_MAXVBL", "60000")
    with open(os.path.join(work, "run.log"), "w") as log:
        si = subprocess.STARTUPINFO()
        si.dwFlags, si.wShowWindow = subprocess.STARTF_USESHOWWINDOW, 7     # minimised, without taking focus
        r = subprocess.run([os.path.join(fc, "flycast.exe"), FC_DISC if DC else FC_ROM], cwd=fc, env=e, startupinfo=si,
                           stdout=log, stderr=subprocess.STDOUT, timeout=3600)
    print("fc: exit", r.returncode)
    err = os.path.join(fc, "hunt_lua_err.txt")
    if os.path.exists(err):
        print("fc lua:", open(err).read())
        os.remove(err)


def frames(path):
    size = 8 + sum(n for _, n in DUMP)
    data = open(path, "rb").read()
    out = []
    for i in range(0, len(data) - size + 1, size):
        rec = data[i:i + size]
        assert rec[:4] == b"HUNT"
        parts, at = {}, 8
        for name, n in DUMP:
            parts[name] = rec[at:at + n]
            at += n
        parts["host"] = struct.unpack_from("<I", rec, 4)[0]
        out.append(parts)
    return out


def fields():
    """PLAYER_WORK's fields: (offset, size, name, kind) with kind 'p' pointer, 'f' float, 'i' integer."""
    out = []
    text = open(os.path.join(DECOMP, "include", "pl_work.h")).read()
    body = text[text.index("typedef struct PLAYER_WORK {"):text.index("} PLAYER_WORK ;")]
    for line in body.splitlines()[1:]:
        m = re.match(r"\s*(.+?)\s*;\s*/\*\s*([0-9a-f]{3})\b", line)
        if not m:
            continue
        decl, off = m.group(1), int(m.group(2), 16)
        if DC and off > RANK:
            off += 8
        name = re.findall(r"(\w+)\s*(?:\[[^\]]*\])*\s*(?:\)\s*\(.*\))?$", decl)
        name = re.search(r"\(\s*\*+\s*(\w+)", decl).group(1) if "(" in decl else (name[0] if name else decl)
        kind = "p" if "*" in decl else "f" if re.match(r"(Float|VEC\d|MATRIX|NLCOLOR)\b", decl) else "i"
        out.append([off, 0, name, kind])
    out.sort()
    for i, f in enumerate(out):
        f[1] = (out[i + 1][0] if i + 1 < len(out) else PLW) - f[0]
    return out


def show(fld, raw):
    if fld[3] == "f" and fld[1] % 4 == 0:
        return " ".join("%.4f" % v for v in struct.unpack("<%df" % (fld[1] // 4), raw))
    if fld[1] in (1, 2, 4):
        return str(int.from_bytes(raw, "little", signed=True))
    return raw.hex()


BASES = None
PORT_IMAGE = (0x400000, 0x4000000)      # the port's program: a pointer into its data, a table's
BOARD_IMAGE = (0x8C000000 if DC else 0x0C000000, 0x1000000)     # and the board's, or another host's build's


def pointers(x, y):
    """x the port's pointer and y the board's to the same place: the same work, or both into the programs'
    data (a table's, which can't be told apart)."""
    for (pb, nb, n) in BASES or ():
        if 0 <= x - pb < n and x - pb == y - nb:
            return True
    return PORT_IMAGE[0] <= x < PORT_IMAGE[1] and 0 <= y - BOARD_IMAGE[0] < BOARD_IMAGE[1]


def same(fld, a, b, wa=None, wb=None):
    """wa and wb: the whole works, for a field that a work's own data covers with a pointer."""
    if fld[3] == "p":
        return True
    if a == b:
        return True
    if fld[1] == 4 and pointers(*struct.unpack("<II", a + b)):
        return True
    if wa is not None:
        lo, hi = fld[0] & ~3, fld[0] + fld[1]
        x = struct.unpack_from("<%dI" % ((hi - lo + 3) // 4), wa + bytes(4), lo)
        y = struct.unpack_from("<%dI" % ((hi - lo + 3) // 4), wb + bytes(4), lo)
        if all(u == v or pointers(u, v) for u, v in zip(x, y)):
            return True
    if fld[3] == "f" and fld[1] % 4 == 0 and TOL:
        va = struct.unpack("<%df" % (fld[1] // 4), a)
        vb = struct.unpack("<%df" % (fld[1] // 4), b)
        return all(abs(x - y) <= TOL * max(1.0, abs(x)) or x != x for x, y in zip(va, vb))
    return False


IGNORE = set(os.environ.get("HUNT_IGNORE", "").split(",")) - {""}
TOL = float(os.environ.get("HUNT_TOL", "0"))    # floats the same to this fraction; 0: to the bit


def lists(rec, base, behind):
    """Each work list's slots in its order (a freed work keeps its fields till it is used again, and the pools'
    slots differ with what came before the trace)."""
    out = []
    for k in range(KINDS):
        p, slots = struct.unpack_from("<I", rec["free_top"], 8 + 4 * k)[0], []
        while p and len(slots) < WORKS:
            s = (p - base) // WORK
            if not 0 <= s < WORKS:
                break
            slots.append(s)
            p = struct.unpack_from("<I", rec["work_buff"], s * WORK + behind)[0]
        out.append(slots)
    return out


def compare(out, limit=60, sub="port", quiet=False, other="fc"):
    """Each fighter field's first difference in frame order (those that differ from the trace's first frame,
    picked before both were in step, apart); with the works, each list's works side by side, in its order."""
    a, b = frames(os.path.join(out, sub, "trace.bin")), frames(os.path.join(out, other, "trace.bin"))
    if not quiet:
        print("frames: %s %d, %s %d" % (sub, len(a), other, len(b)))
    global BASES
    if BASES is None:
        ps, ns = port_syms(), naomi_syms()
        BASES = [(ps["player_work"], ns["player_work"], PLW * FIGHTERS),
                 (ps["work_buff"], ns["work_buff"], WORK * WORKS)]
    fl = [f for f in fields() if f[2] not in IGNORE]
    wfl = [f for f in fl if f[0] + f[1] <= WORK]
    behind = [f[0] for f in fields() if f[2] == "work_next"][0]
    seen, report, start = set(), [], []
    for i in range(min(len(a), len(b))):
        ga = struct.unpack_from("<i", a[i]["SystemWork"], SYS["game_timer"])[0]
        gb = struct.unpack_from("<i", b[i]["SystemWork"], SYS["game_timer"])[0]
        if ga != gb and "game_timer" not in seen:
            seen.add("game_timer")
            report.append("t%d game_timer %s %d %s %d" % (i, sub, ga, other, gb))
        if a[i]["Krnd1"][:2] != b[i]["Krnd1"][:2] and "rnd" not in seen:
            seen.add("rnd")
            report.append("t%d gt %d random state: %s %s %s %s" % (i, ga, sub, a[i]["Krnd1"][:2].hex(), other,
                                                                   b[i]["Krnd1"][:2].hex()))
        for p in range(FIGHTERS):
            pa, pb = a[i]["player_work"][p * PLW:(p + 1) * PLW], b[i]["player_work"][p * PLW:(p + 1) * PLW]
            for f in fl:
                x, y = pa[f[0]:f[0] + f[1]], pb[f[0]:f[0] + f[1]]
                if (p, f[2]) not in seen and not same(f, x, y, pa, pb):
                    seen.add((p, f[2]))
                    line = "t%d gt %d pl%d %s: %s %s %s %s" % (i, ga, p, f[2], sub, show(f, x), other, show(f, y))
                    (start if i == 0 else report).append(line)
        if "work_buff" not in a[i]:
            continue
        la, lb = lists(a[i], BASES[1][0], behind), lists(b[i], BASES[1][1], behind)
        for k in range(KINDS):
            if len(la[k]) != len(lb[k]) and ("n", k) not in seen:
                seen.add(("n", k))
                report.append("t%d gt %d list %d: %s %d works, %s %d" % (i, ga, k, sub, len(la[k]), other, len(lb[k])))
            for n, (sa, sb) in enumerate(zip(la[k], lb[k])):
                wa = a[i]["work_buff"][sa * WORK:(sa + 1) * WORK]
                wb = b[i]["work_buff"][sb * WORK:(sb + 1) * WORK]
                for f in wfl:
                    x, y = wa[f[0]:f[0] + f[1]], wb[f[0]:f[0] + f[1]]
                    if (k, f[2]) not in seen and not same(f, x, y, wa, wb):
                        seen.add((k, f[2]))
                        line = "t%d gt %d list %d work %d (type %d) %s: %s %s %s %s" % (
                            i, ga, k, n, wa[[g[0] for g in wfl if g[2] == "type"][0]], f[2], sub, show(f, x), other,
                            show(f, y))
                        (start if i == 0 else report).append(line)
    if not quiet:
        if start:
            print("as the trace starts (picked before both were in step):")
            print("\n".join("  " + line for line in start))
        print("\n".join(report[:limit]) if report else "no differences in %d frames" % min(len(a), len(b)))
    return report


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    script, out = os.path.abspath(args[0]), os.path.abspath(args[1])
    os.makedirs(out, exist_ok=True)
    if "--compare-only" not in sys.argv:
        if "--fc-only" not in sys.argv:
            run_port(script, out)
        if "--port-only" not in sys.argv:
            run_fc(script, out)
    if os.path.exists(os.path.join(out, "port", "trace.bin")) and os.path.exists(os.path.join(out, "fc", "trace.bin")):
        compare(out)


if __name__ == "__main__":
    main()
