#!/bin/sh
# usage: tools/linux/build.sh VERSION OUTDIR   (Linux, or Git Bash with Docker Desktop)
# The Linux release, as CI makes it: the game for 32-bit x86 in Dockerfile's toolchain (build-linux), then
# package.sh into OUTDIR. CVS2_DECOMP: the decompilation (default: the tree around ports/).
set -eu
v=${1:?usage: build.sh VERSION OUTDIR} out=${2:?usage: build.sh VERSION OUTDIR}
port=$(cd "$(dirname "$0")/../.." && pwd)
dec=$(cd "${CVS2_DECOMP:-$port/..}" && pwd)
# the packages' file times: the commit's
SOURCE_DATE_EPOCH=${SOURCE_DATE_EPOCH:-$(git -C "$port" log -1 --format=%ct 2> /dev/null || echo 0)}
export SOURCE_DATE_EPOCH
mkdir -p "$out"
out=$(cd "$out" && pwd)
host() { (cd "$1" && { pwd -W 2>/dev/null || pwd; }); }

# the relay beside the game: the 64-bit static one, which any Linux server runs
sh "$port/tools/linux/relay.sh" "$v" "$port/build-linux/relay" > /dev/null
docker build --platform linux/386 -q -t cvs2-linux-i386 "$(host "$port/tools/linux")" > /dev/null
# setarch: cmake takes the processor from uname, which says x86_64 in a 32-bit container
MSYS_NO_PATHCONV=1 docker run --rm --platform linux/386 -v "$(host "$port"):/port" -v "$(host "$dec"):/decomp:ro" \
    -v "$(host "$out"):/out" -e CVS2_DECOMP=/decomp -e SOURCE_DATE_EPOCH -w /port cvs2-linux-i386 setarch i686 sh -c \
    "cmake -S . -B build-linux -G Ninja -DCMAKE_PREFIX_PATH=/opt/sdl3 -DCVS2_DECOMP=/decomp -DCVS2_VERSION=$v > /dev/null &&
     sh tools/ninja_check.sh build-linux cvs2 cvs2dc cvs2-relay && sh tools/linux/package.sh $v build-linux /out"
