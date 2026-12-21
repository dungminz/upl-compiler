#!/bin/sh
set -eu

ROOT=$(CDPATH= cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"

for tool in make gcc flex bison jasmin java; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "Missing required test tool: $tool" >&2
        exit 2
    fi
done

make >/dev/null
TMP_ROOT=$(mktemp -d "${TMPDIR:-/tmp}/upl-tests.XXXXXX")
trap 'rm -rf "$TMP_ROOT"' EXIT HUP INT TERM

passed=0
failed=0

fail_case() {
    echo "FAIL $1" >&2
    failed=$((failed + 1))
}

pass_case() {
    echo "PASS $1"
    passed=$((passed + 1))
}

compare_file() {
    expected=$1
    actual=$2
    label=$3
    if ! cmp -s "$expected" "$actual"; then
        echo "Mismatch: $label" >&2
        diff -u "$expected" "$actual" >&2 || true
        return 1
    fi
}

run_valid() {
    id=$1
    source=$2
    mode=$3
    expected_out=$4
    expected_ast=$5
    expected_tac=$6
    case_dir="$TMP_ROOT/$id"
    mkdir -p "$case_dir"
    input="$case_dir/$id.upl"
    cp "$source" "$input"

    if ! ./upl "$input" >"$case_dir/compiler.stdout" 2>"$case_dir/compiler.stderr"; then
        echo "Compiler rejected valid case: $id" >&2
        cat "$case_dir/compiler.stderr" >&2
        fail_case "$id"
        return
    fi

    if [ ! -f "$case_dir/$id.class" ] || [ ! -f "$case_dir/$id.j" ] || [ ! -f "$case_dir/$id.tac" ]; then
        echo "Compiler did not create TAC, Jasmin, and class for: $id" >&2
        fail_case "$id"
        return
    fi
    if [ "$expected_ast" != "-" ] && ! compare_file "$expected_ast" "$case_dir/$id.ast" "$id AST"; then
        fail_case "$id"
        return
    fi
    if [ "$expected_tac" != "-" ] && ! compare_file "$expected_tac" "$case_dir/$id.tac" "$id TAC"; then
        fail_case "$id"
        return
    fi
    if [ "$mode" = "run" ]; then
        if ! java -cp "$case_dir" "$id" >"$case_dir/program.out" 2>"$case_dir/java.stderr"; then
            echo "Generated class failed on JVM: $id" >&2
            cat "$case_dir/java.stderr" >&2
            fail_case "$id"
            return
        fi
        if ! compare_file "$expected_out" "$case_dir/program.out" "$id output"; then
            fail_case "$id"
            return
        fi
    fi
    pass_case "$id"
}

run_invalid() {
    id=$1
    source=$2
    expected_err=$3
    case_dir="$TMP_ROOT/$id"
    mkdir -p "$case_dir"
    input="$case_dir/$id.upl"
    cp "$source" "$input"

    if ./upl "$input" >"$case_dir/compiler.stdout" 2>"$case_dir/compiler.stderr"; then
        echo "Compiler accepted invalid case: $id" >&2
        fail_case "$id"
        return
    fi
    if ! compare_file "$expected_err" "$case_dir/compiler.stderr" "$id diagnostics"; then
        fail_case "$id"
        return
    fi
    if [ -e "$case_dir/$id.class" ] || [ -e "$case_dir/$id.tac" ] || [ -e "$case_dir/$id.j" ]; then
        echo "Compiler emitted target code for invalid case: $id" >&2
        fail_case "$id"
        return
    fi
    pass_case "$id"
}

echo "01: lexer, parser, AST"
run_valid B1_V01 tests/assignment1/valid/minimal.upl compile - - -
run_valid B1_V02 tests/assignment1/valid/tokens_comments.upl compile - - -
run_valid B1_V03 tests/assignment1/valid/precedence_ast.upl compile - tests/expected/ast/B1_V03.ast.expected -
run_valid B1_V04 tests/assignment1/valid/control_flow_ast.upl compile - tests/expected/ast/B1_V04.ast.expected -
run_valid B1_V05 tests/assignment1/valid/for_optional_parts.upl compile - - -
run_invalid B1_L01 tests/assignment1/lexical_errors/unsupported_character.upl tests/expected/errors/B1_L01.err
run_invalid B1_L02 tests/assignment1/lexical_errors/unterminated_comment.upl tests/expected/errors/B1_L02.err
run_invalid B1_S01 tests/assignment1/syntax_errors/missing_semicolon.upl tests/expected/errors/B1_S01.err
run_invalid B1_S02 tests/assignment1/syntax_errors/missing_end.upl tests/expected/errors/B1_S02.err
run_invalid B1_S03 tests/assignment1/syntax_errors/invalid_identifier_shape.upl tests/expected/errors/B1_S03.err
run_invalid B1_S04 tests/assignment1/syntax_errors/multiple_syntax_errors.upl tests/expected/errors/B1_S04.err

echo "02: semantic analysis, TAC, JVM"
run_valid B2_V01 tests/assignment2/valid/expressions_and_types.upl run tests/expected/output/B2_V01.out - tests/expected/tac/B2_V01.tac.expected
run_valid B2_V02 tests/assignment2/valid/shadowing_scopes.upl run tests/expected/output/B2_V02.out - -
run_valid B2_V03 tests/assignment2/valid/if_branches.upl run tests/expected/output/B2_V03.out - tests/expected/tac/B2_V03.tac.expected
run_valid B2_V04 tests/assignment2/valid/do_while.upl run tests/expected/output/B2_V04.out - tests/expected/tac/B2_V04.tac.expected
run_valid B2_V05 tests/assignment2/valid/for_forms.upl run tests/expected/output/B2_V05.out - tests/expected/tac/B2_V05.tac.expected
run_valid B2_V06 tests/assignment2/valid/nested_control.upl run tests/expected/output/B2_V06.out - -
run_valid B2_V07 tests/assignment2/valid/integer_constants.upl run tests/expected/output/B2_V07.out - -
run_valid B2_V08 tests/assignment2/valid/empty_for.upl compile - - tests/expected/tac/B2_V08.tac.expected
run_invalid B2_E01 tests/assignment2/semantic_errors/declaration_order.upl tests/expected/errors/B2_E01.err
run_invalid B2_E02 tests/assignment2/semantic_errors/duplicates.upl tests/expected/errors/B2_E02.err
run_invalid B2_E03 tests/assignment2/semantic_errors/initializers_assignments.upl tests/expected/errors/B2_E03.err
run_invalid B2_E04 tests/assignment2/semantic_errors/arithmetic_comparisons.upl tests/expected/errors/B2_E04.err
run_invalid B2_E05 tests/assignment2/semantic_errors/conditions.upl tests/expected/errors/B2_E05.err
run_invalid B2_E06 tests/assignment2/semantic_errors/scope_escape.upl tests/expected/errors/B2_E06.err
run_invalid B2_E07 tests/assignment2/semantic_errors/multiple_errors.upl tests/expected/errors/B2_E07.err

echo "Test cases: $passed passed, $failed failed"
[ "$failed" -eq 0 ]
