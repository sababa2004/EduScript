#!/usr/bin/env sh

set -u

script_dir=${0%/*}
project_root=$(CDPATH= cd -- "$script_dir/.." && pwd)
executable="$project_root/build/eduscript"

if [ ! -x "$executable" ] && [ -x "$project_root/build/eduscript.exe" ]; then
    executable="$project_root/build/eduscript.exe"
fi

if [ ! -x "$executable" ]; then
    printf '%s\n' "Test runner: build/eduscript was not found. Run make first." >&2
    exit 1
fi

passed=0
failed=0

run_case() {
    category=$1
    source_file=$2
    expected_file=$3
    actual_file=$(mktemp)

    if [ "$category" = "valid" ]; then
        "$executable" "$source_file" >"$actual_file" 2>&1
        status=$?
    else
        "$executable" "$source_file" >/dev/null 2>"$actual_file"
        status=$?
    fi

    if [ "$category" = "valid" ] && [ "$status" -eq 0 ] && diff -u --strip-trailing-cr "$expected_file" "$actual_file" >/dev/null; then
        printf 'PASS %s\n' "$source_file"
        passed=$((passed + 1))
    elif [ "$category" = "invalid" ] && [ "$status" -eq 1 ] && diff -u --strip-trailing-cr "$expected_file" "$actual_file" >/dev/null; then
        printf 'PASS %s\n' "$source_file"
        passed=$((passed + 1))
    else
        printf 'FAIL %s\n' "$source_file"
        failed=$((failed + 1))
    fi

    rm -f "$actual_file"
}

for source_file in "$project_root"/tests/valid/*.edu; do
    run_case valid "$source_file" "${source_file%.edu}.expected.txt"
done

for source_file in "$project_root"/tests/invalid/*.edu; do
    run_case invalid "$source_file" "${source_file%.edu}.expected.txt"
done

printf 'Summary: %s passed, %s failed\n' "$passed" "$failed"
[ "$failed" -eq 0 ]
