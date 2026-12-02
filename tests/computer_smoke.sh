# AI-generated (Claude Code)
#
# !/usr/bin/env bash
# Plays computer vs computer games and checks the program doesn't crash, hang
# or print "Illegal move." (the moves are random so we can't compare outputs)
#
# Usage (in WSL after make):
#   bash tests/computer_smoke.sh [games] [level] [moves] [seconds]
#   defaults: 20 games, level 1, 300 moves, 20 seconds per game (120 for level 4)

set -u
cd "$(dirname "$0")/.." || exit 1

GAMES=${1:-20}
LEVEL=${2:-1}
MOVES=${3:-300}
if [ "$LEVEL" = "4" ]; then
    LIMIT=${4:-120}
else
    LIMIT=${4:-20}
fi

if [ ! -x ./chess ]; then
    echo "./chess not found, run make first"
    exit 1
fi

# outputs of failed games go here
outdir="tests/smoke_failures"
rm -rf "$outdir"
mkdir -p "$outdir"
input="$outdir/input.txt"

# input for one game: start it and keep sending move
{
    echo "game computer$LEVEL computer$LEVEL"
    for ((i = 0; i < MOVES; i++)); do echo "move"; done
} > "$input"

fail=0; mate=0; stale=0; unfinished=0

for ((g = 1; g <= GAMES; g++)); do
    out="$outdir/level${LEVEL}_game$g.out"
    timeout "$LIMIT" ./chess < "$input" > "$out" 2>&1
    code=$?

    reason=""
    if [ "$code" -ne 0 ]; then
        reason="exit code $code (crash, or timeout if 124)"
    elif grep -q "Illegal move." "$out"; then
        reason="computer made an illegal move"
    fi

    if grep -q "Checkmate!" "$out"; then ((mate++))
    elif grep -q "Stalemate!" "$out"; then ((stale++))
    else ((unfinished++))
    fi

    if [ -n "$reason" ]; then
        ((fail++))
        echo "FAIL game $g: $reason -> $out"
    else
        rm -f "$out"   # keep only failing games
    fi
done

echo "----"
echo "level $LEVEL, $GAMES games, up to $MOVES moves each"
echo "checkmate: $mate  stalemate: $stale  unfinished: $unfinished"
echo "failed: $fail"
if [ "$fail" -gt 0 ]; then
    echo "failing game outputs are in $outdir"
    exit 1
fi
rm -rf "$outdir"
echo "all passed"
