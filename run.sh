#!/bin/sh
set -eu

usage() {
    echo "Usage: $0 [--build] file.upl [output-dir]" >&2
    exit 2
}

build_only=0
src=
out=
for arg do
    case "$arg" in
        --build) [ "$build_only" -eq 0 ] || usage; build_only=1 ;;
        --*) usage ;;
        *)
            if [ -z "$src" ]; then
                src=$arg
            elif [ -z "$out" ]; then
                out=$arg
            else
                usage
            fi ;;
    esac
done
[ -n "$src" ] || usage
out=${out:-.}

make
mkdir -p "$out"
if [ "$build_only" -eq 1 ]; then
    ./upl --tac "$src" > "$out/UplMain.tac"
    ./upl --jasmin "$src" > "$out/UplMain.j"
    jasmin -d "$out" "$out/UplMain.j"
else
    tmp=$(mktemp)
    trap 'rm -f "$tmp"' EXIT
    ./upl --jasmin "$src" > "$tmp"
    jasmin -d "$out" "$tmp"
fi

if [ "$build_only" -eq 0 ]; then
    java -cp "$out" UplMain
fi
