#!/bin/sh
# Run an AVR program in QEMU's Arduino Mega 2560 and report whether it passed.
#
# CMake runs this through CMAKE_CROSSCOMPILING_EMULATOR.  The program writes to
# USART0, which QEMU connects to stdout, and finishes with a "DONE rc=<n>" line;
# the machine never exits by itself, so stop it once that line appears.
#
#   usage: run_in_qemu.sh <program> [timeout-seconds]

program=$1
timeout=${2:-60}
output=$(mktemp)
qemu=
trap 'kill "$qemu" 2>/dev/null; rm -f "$output"' EXIT

qemu-system-avr -machine mega2560 -bios "$program" -nographic \
    -serial stdio -monitor none >"$output" 2>&1 &
qemu=$!

waited=0
while [ "$waited" -lt $((timeout * 10)) ] && ! grep -q '^DONE rc=[0-9]' "$output"; do
    sleep 0.1
    waited=$((waited + 1))
done

kill "$qemu" 2>/dev/null
wait "$qemu" 2>/dev/null

cat "$output"
grep -q '^DONE rc=[0-9]' "$output" ||
    echo "run_in_qemu.sh: no DONE line within ${timeout} s, so the program hung or crashed" >&2
grep -q '^DONE rc=0' "$output"
