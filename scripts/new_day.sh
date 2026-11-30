#!/usr/bin/env bash

# Automatically export all variables from .env
while IFS== read -r key value; do
  printf -v "$key" %s "$value" && export "$key"
done <.env


# Scaffold a new day: ./scripts/new_day.sh 3
set -euo pipefail

if [[ $# -ne 1 ]] || ! [[ $1 =~ ^[0-9]+$ ]] || (( 10#$1 < 1 || 10#$1 > 25 )); then
  echo "usage: $0 <day 1-25>" >&2
  exit 1
fi

root="$(cd "$(dirname "$0")/.." && pwd)"
n=$((10#$1))
dd=$(printf "%02d" "$n")
dir="$root/src/day-$dd"; src="$dir/solution.cpp"
input="$root/inputs/day-$dd.txt"

if [[ -s $src ]]; then
  echo "src/day-$dd/solution.cpp already exists"
else
  mkdir -p "$dir"; cp "$root/templates/solution.cpp.in" "$src"
  echo "created src/day-$dd/solution.cpp"
fi

if [[ -e $input ]]; then
  echo "inputs/day-$dd.txt already exists"
elif [[ -n ${AOC_SESSION_COOKIE:-} ]]; then
  curl -fsS --cookie "session=$AOC_SESSION_COOKIE" \
    -A "aoc-2026 cmake template" \
    "https://adventofcode.com/2026/day/$n/input" -o "$input"
  echo "downloaded inputs/day-$dd.txt"
else
  touch "$input"
  echo "created empty inputs/day-$dd.txt"
fi
