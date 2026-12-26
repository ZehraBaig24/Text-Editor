#!/usr/bin/env bash
# Usage: ./check.sh <file_saved_by_your_editor> <expected_file>
# Byte-exact comparison; prints a readable diff on mismatch.
if cmp -s "$1" "$2"; then echo "PASS  $1"; else echo "FAIL  $1 vs $2"; diff <(cat -A "$1") <(cat -A "$2") | head -20; exit 1; fi
