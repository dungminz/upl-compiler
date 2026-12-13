#!/bin/sh
set -eu

if [ "$#" -lt 1 ] || [ "$#" -gt 2 ]; then
    echo "Usage: $0 file.upl [output-dir]" >&2
    exit 2
fi

src=$1
out=${2:-.}
tmp=$(mktemp)
trap 'rm -f "$tmp"' EXIT

make
./upl --jasmin "$src" > "$tmp"
mkdir -p "$out"
jasmin -d "$out" "$tmp"
