#!/bin/bash
# Downloads the remote Source tarballs referenced by a spec into
# ~/RPM/SOURCES (ALT rpmbuild does not fetch remote sources itself).
# Already downloaded files are kept as a cache. Usage:
#     download_sources.sh <spec> [spec...]
set -eu

DEST=${RPM_SOURCES_DIR:-$HOME/RPM/SOURCES}
mkdir -p "$DEST"

fetch() {
    if command -v curl >/dev/null 2>&1; then
        curl -fsSL --retry 3 -o "$2" "$1"
    elif command -v wget >/dev/null 2>&1; then
        wget -q -O "$2" "$1"
    else
        echo "neither curl nor wget is available" >&2
        return 1
    fi
}

for spec in "$@"; do
    rpmspec -P "$spec" | grep -E '^Source[0-9]+: ' | sed 's/^Source[0-9]*: //' |
    while read -r src; do
        [ -n "$src" ] || continue
        # the part after "#/" is the local file name rpm resolves the
        # Source to; without an anchor the URL basename is used
        url=${src%%#*}
        f=${src##*#/}
        [ "$f" = "$src" ] && f=$(basename "$url")
        if [ -f "$DEST/$f" ]; then
            echo "skip $f (cached)"
        else
            echo "fetch $url -> $f"
            fetch "$url" "$DEST/$f"
        fi
    done
done
