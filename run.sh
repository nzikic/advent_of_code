#!/usr/bin/env sh

set -ex

if [ -z "$1" ] || [ -z "$2" ]; then
    echo "Usage: '$0 <year> <day number>'"
    echo "  e.g. '$0 2026 3' would run day 3 from 2026 with it's corresponding input"
    exit 1;
fi

YEAR=$1
DAY=$2

case "$DAY" in
    [1-9]|1[0-2]) ;;
    *) echo "invalid day" && exit 1 ;;
esac

SCRIPT_DIR=$(dirname "$0")
INSTALL_DIR="$SCRIPT_DIR/out/install/$YEAR"
PROGRAM="$INSTALL_DIR/$DAY"
INPUT="$INSTALL_DIR/input_$DAY"

"$PROGRAM" < "$INPUT"
