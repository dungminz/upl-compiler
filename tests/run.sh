#!/bin/sh
set -eu

make >/dev/null

for f in tests/valid/*.upl tests/semantic/valid_scopes.upl examples/*.upl; do
    ./upl --tac "$f" >/dev/null
done

for f in tests/semantic/invalid_*.upl tests/lexical_errors/*.upl \
         tests/syntax_errors/*.upl tests/multiline_errors/*.upl; do
    if ./upl --tac "$f" >/dev/null 2>&1; then
        echo "Expected failure: $f" >&2
        exit 1
    fi
done

./upl --tac examples/control_flow.upl | diff -u examples/control_flow.tac -
echo "All compiler tests passed"
