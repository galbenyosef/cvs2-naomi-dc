#!/bin/sh
# usage: tools/linux/relay.sh VERSION OUTDIR   (64-bit Linux with gcc, or Git Bash with Docker Desktop)
# cvs2-relay for a 64-bit Linux server, one static file that needs nothing else: OUTDIR/cvs2-relay-linux-x86_64-
# VERSION.tar.gz (the relay, LICENSE.txt and GekkoNet's licence) and its .sha256. Elsewhere it runs itself in
# Debian's image (RELAY_IMAGE). Every file has the commit's time (SOURCE_DATE_EPOCH).
set -eu
v=${1:?usage: relay.sh VERSION OUTDIR} out=${2:?usage: relay.sh VERSION OUTDIR}
port=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "$out"
out=$(cd "$out" && pwd)
SOURCE_DATE_EPOCH=${SOURCE_DATE_EPOCH:-$(git -C "$port" log -1 --format=%ct 2> /dev/null || echo 0)}
export SOURCE_DATE_EPOCH
lic=${RELAY_LICENSE:-$port/LICENSE}; [ -f "$lic" ] || lic=${CVS2_DECOMP:-$port/..}/LICENSE    # the public tree's root
lic=$(cd "$(dirname "$lic")" && pwd)/$(basename "$lic")

if [ "$(uname -s)-$(uname -m)" != Linux-x86_64 ] || ! command -v gcc > /dev/null; then
    host() { (cd "$1" && { pwd -W 2>/dev/null || pwd; }); }
    MSYS_NO_PATHCONV=1 docker run --rm --platform linux/amd64 -v "$(host "$port"):/port:ro" -v "$(host "$out"):/out" \
        -v "$(host "$(dirname "$lic")"):/lic:ro" -e SOURCE_DATE_EPOCH -e RELAY_LICENSE="/lic/$(basename "$lic")" \
        "${RELAY_IMAGE:-debian:bookworm-slim}" sh -c \
        "apt-get update -qq > /dev/null && apt-get install -y -qq gcc libc6-dev > /dev/null 2>&1 &&
         sh /port/tools/linux/relay.sh '$v' /out"
    exit
fi

name=cvs2-relay-linux-x86_64-$v
stage=$(mktemp -d)
s=$stage/$name
mkdir -p "$s/licenses"
gcc -std=gnu99 -O2 -Wall -Werror -static -s -I"$port/port/net" -I"$port/port/ext/gekkonet/include" \
    -o "$s/cvs2-relay" "$port/port/relay/cvs2_relay.c"
cp "$lic" "$s/LICENSE.txt"
cp "$port/port/ext/gekkonet/LICENSE" "$s/licenses/GekkoNet.txt"
chmod 755 "$s/cvs2-relay"
chmod 644 "$s/LICENSE.txt" "$s/licenses/GekkoNet.txt"
tar --sort=name --owner=0 --group=0 --numeric-owner --mtime="@$SOURCE_DATE_EPOCH" -C "$stage" -cf "$stage/$name.tar" "$name"
gzip -9n < "$stage/$name.tar" > "$out/$name.tar.gz"
(cd "$out" && sha256sum "$name.tar.gz" > "$name.tar.gz.sha256")
rm -rf "$stage"
ls -l "$out/$name.tar.gz"
