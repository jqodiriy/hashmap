#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="$SCRIPT_DIR/src"
BUILD_DIR="$SCRIPT_DIR/build"

SOURCE_FILE="main.c"
INPUT_FILE=""
FORCE_REBUILD=0
PROGRAM_ARGS=()

usage() {
    cat <<'EOF'
Usage: ./run.sh [source.c] [options] [--] [program args...]

Compile and run a C source file (default: main.c).

Options:
  -h, --help          Show this help
  -i, --input FILE    Feed FILE contents to the program via stdin
  -r, --rebuild       Force recompile even if binary is up to date

Examples:
  ./run.sh
  ./run.sh main.c
  ./run.sh a.c
  ./run.sh a.c 42 hello
  ./run.sh main.c --input data.txt
  echo "some input" | ./run.sh a.c
EOF
}

resolve_source() {
    local file="$1"

    if [[ "$file" == */* ]]; then
        if [[ -f "$file" ]]; then
            printf '%s\n' "$file"
            return 0
        fi
        echo "Error: source file not found: $file" >&2
        return 1
    fi

    if [[ -f "$SRC_DIR/$file" ]]; then
        printf '%s\n' "$SRC_DIR/$file"
        return 0
    fi

    if [[ -f "$SCRIPT_DIR/$file" ]]; then
        printf '%s\n' "$SCRIPT_DIR/$file"
        return 0
    fi

    echo "Error: source file not found: $file (looked in src/ and project root)" >&2
    return 1
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        -h|--help)
            usage
            exit 0
            ;;
        -i|--input)
            [[ $# -lt 2 ]] && { echo "Error: $1 requires a file path." >&2; exit 1; }
            INPUT_FILE="$2"
            shift 2
            ;;
        -r|--rebuild)
            FORCE_REBUILD=1
            shift
            ;;
        --)
            shift
            PROGRAM_ARGS+=("$@")
            break
            ;;
        -*)
            echo "Error: unknown option: $1" >&2
            usage >&2
            exit 1
            ;;
        *.c)
            SOURCE_FILE="$1"
            shift
            ;;
        *)
            PROGRAM_ARGS+=("$1")
            shift
            ;;
    esac
done

SRC="$(resolve_source "$SOURCE_FILE")"
BIN_NAME="$(basename "$SOURCE_FILE" .c)"
BIN="$BUILD_DIR/$BIN_NAME"

mkdir -p "$BUILD_DIR"

needs_build=0
if [[ ! -x "$BIN" ]] || [[ "$FORCE_REBUILD" -eq 1 ]]; then
    needs_build=1
elif [[ "$SRC" -nt "$BIN" ]]; then
    needs_build=1
fi

if [[ "$needs_build" -eq 1 ]]; then
    echo "Compiling $SRC ..."
    gcc -Wall -Wextra -Wpedantic -std=c11 -g "$SRC" -o "$BIN"
fi

run_program() {
    exec "$BIN" "${PROGRAM_ARGS[@]}"
}

if [[ -n "$INPUT_FILE" ]]; then
    [[ -f "$INPUT_FILE" ]] || { echo "Error: input file not found: $INPUT_FILE" >&2; exit 1; }
    "$BIN" "${PROGRAM_ARGS[@]}" < "$INPUT_FILE"
elif [[ -p /dev/stdin ]] || [[ ! -t 0 ]]; then
    "$BIN" "${PROGRAM_ARGS[@]}"
else
    run_program
fi
