#!/bin/sh
set -e

if [ -t 1 ] && [ -z "$NO_COLOR" ]; then
    RED=$(printf '\033[0;31m')
    GREEN=$(printf '\033[0;32m')
    CYAN=$(printf '\033[0;36m')
    BOLD=$(printf '\033[1m')
    RESET=$(printf '\033[0m')
else
    RED=''; GREEN=''; CYAN=''; BOLD=''; RESET=''
fi

info() { printf '%s==>%s %s%s%s\n' "$CYAN" "$RESET" "$BOLD" "$1" "$RESET"; }
ok()   { printf '%s==>%s %s\n' "$GREEN" "$RESET" "$1"; }
fail() { printf '%s==> error:%s %s\n' "$RED" "$RESET" "$1" >&2; }

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)

if [ -z "$1" ]; then
    fail "usage: $(basename "$0") <expression> [var-values...]"
    exit 1
fi

EXPR=$1
shift

info "Compiling expression: $EXPR"
if ! "$SCRIPT_DIR/build/excc" "$EXPR" -o /tmp/out.s; then
    fail "failed to compile expression"
    exit 1
fi

info "Assembling with gcc"
if ! gcc /tmp/out.s -o /tmp/out; then
    fail "failed to assemble/link"
    exit 1
fi

info "Running compiled program"
if /tmp/out "$@"; then
    ok "Done"
else
    status=$?
    fail "program exited with status $status"
    exit $status
fi
