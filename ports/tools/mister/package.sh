#!/bin/sh
# usage: tools/mister/package.sh VERSION OUTDIR   (Git Bash)
# The MiSTer package: OUTDIR/cvs2-mister-VERSION.tar.gz (files below /media/fat, with games/cvs2/MANIFEST) and
# cvs2_setup.sh beside it, which installs it. PND_EXE: the game (build-pnd/cvs2-pinedra); WRAPPER: MiSTer_CVS2
# (build-hps.sh's, in build/mister). US=1: the game has the US disc's (CVS2_US), and gets its menu entry.
set -e
v=${1:?usage: package.sh VERSION OUTDIR} out=${2:?usage: package.sh VERSION OUTDIR}
port=$(cd "$(dirname "$0")/../.." && pwd)
exe=${PND_EXE:-$port/build-pnd/cvs2-pinedra} wrapper=${WRAPPER:-$port/build/mister/MiSTer_CVS2}
name=cvs2-mister-$v
s=$out/$name
rm -rf "$s" && mkdir -p "$s/games/cvs2/bin" "$s/games/cvs2/licenses/MiSTer_CVS2/source" "$s/_Other" "$s/Scripts"
cp "$wrapper" "$s/MiSTer_CVS2"
cp "$exe" "$s/games/cvs2/bin/cvs2-pinedra"
cp "$port/port/mister/cvs2-pinedra.sh" "$s/games/cvs2/cvs2-pinedra"
cp "$port/MISTER.md" "$s/games/cvs2/README.md"
lic=$port/LICENSE; [ -f "$lic" ] || lic=$port/../LICENSE    # the public tree has it at its root
cp "$lic" "$s/games/cvs2/licenses/LICENSE.txt"
cp "$port/NOTICE.md" "$s/games/cvs2/licenses/NOTICE.md"
cp "$port/port/ext/gekkonet/LICENSE" "$s/games/cvs2/licenses/GekkoNet.txt"         # netplay's libraries
cp "$port/port/ext/gekkonet/thirdparty/zpp/LICENSE" "$s/games/cvs2/licenses/zpp_bits.txt"
cp "$port/port/ext/monocypher/LICENCE.md" "$s/games/cvs2/licenses/Monocypher.txt"
cp "$port/tools/mister/agpl/LICENSE" "$port/tools/mister/agpl/NOTICE.md" "$s/games/cvs2/licenses/MiSTer_CVS2/"
cp "$port/tools/mister/agpl/wrapper/"* "$port/tools/mister/build-hps.sh" "$s/games/cvs2/licenses/MiSTer_CVS2/source/"
cp "$port/tools/mister/cvs2_setup.sh" "$port/tools/mister/cvs2_update.sh" "$s/Scripts/"
# one setname for all (one MiSTer.ini section, one button map); the wrapper takes the mode from the file's path
{ echo Arcade:arcade; echo Dreamcast:dc; [ "${US:-0}" != 1 ] || echo "Arcade USA:arcade-0008"; } | while IFS= read -r m; do
    printf '%s\n' '<mistergamedescription>' '  <rbf>pinedra/config/Pinedra Collection</rbf>' \
        '  <setname same_dir="1">CVS2 Pinedra</setname>' "  <file delay=\"0\" type=\"f\" index=\"0\" path=\"${m#*:}\"/>" \
        '</mistergamedescription>' > "$s/_Other/CVS2 ${m%%:*} (Pinedra).mgl"
done
echo "$v" > "$s/games/cvs2/VERSION"
(cd "$s" && find . -type f ! -path ./games/cvs2/MANIFEST | sed 's|^\./||' | LC_ALL=C sort |
    while IFS= read -r f; do sha256sum "$f"; done | sed 's/ \*/  /' > games/cvs2/MANIFEST)
# every file with the commit's time (SOURCE_DATE_EPOCH), so one commit makes the same package
tar --sort=name --owner=0 --group=0 --numeric-owner --mode='u+rwX,go+rX,go-w' --mtime="@${SOURCE_DATE_EPOCH:-0}" \
    -C "$s" -cf "$out/$name.tar" .
gzip -9nf "$out/$name.tar"
cp "$port/tools/mister/cvs2_setup.sh" "$out/cvs2_setup.sh"
(cd "$out" && sha256sum "$name.tar.gz" cvs2_setup.sh > "$name.sha256")
rm -rf "$s"
ls -l "$out/$name.tar.gz" "$out/cvs2_setup.sh"
