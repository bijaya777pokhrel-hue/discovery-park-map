#!/bin/bash
# test_pathfinding.sh
# Tests the shortest-path search in ShortestPath (Production Plan: "Unit test pathfinding").
# Runs the real program with typed input and checks the route and distance it prints.
#
# Run:  make test   (or: make ShortestPath && bash test_pathfinding.sh)

passed=0
failed=0
here="$(cd "$(dirname "$0")" && pwd)"

# run_route <folder> <start> <end>  -> prints the program's output without color codes
run_route() {
	(cd "$1" && printf '%s\n%s\n' "$2" "$3" | ./ShortestPath 2>&1 | sed 's/\x1b\[[0-9;]*m//g')
}

# check <name> <output> <text that must appear>
check() {
	if grep -qF -- "$3" <<< "$2"; then
		passed=$((passed + 1)); echo "PASS  $1"
	else
		failed=$((failed + 1)); echo "FAIL  $1 (expected: $3)"
	fi
}

if [ ! -x "$here/ShortestPath" ]; then
	echo "Build ShortestPath first: make ShortestPath"; exit 1
fi

# ---- Real Discovery Park data (data.txt) ----
out=$(run_route "$here" A100 A101C)
check "A100 to A101C follows the hallway in order" "$out" "A100 --> A101 --> A101A --> A101B --> A101C"
check "A100 to A101C total distance is 14" "$out" "Total distance: 14"

out=$(run_route "$here" A101C A100)
check "route works backwards (A101C to A100)" "$out" "A101C --> A101B --> A101A --> A101 --> A100"
check "backwards distance is the same (14)" "$out" "Total distance: 14"

out=$(run_route "$here" A100 A101H)
check "longest route A100 to A101H is 35" "$out" "Total distance: 35"

out=$(run_route "$here" A101A A101D)
check "route starting mid-hallway (A101A to A101D) is 15" "$out" "Total distance: 15"

out=$(run_route "$here" A101 A101)
check "same start and end means you are already there" "$out" "You are already at A101."

out=$(run_route "$here" A100 A101K)
check "room with no hallway data cannot be reached" "$out" "cannot be reached"

out=$(run_route "$here" a100 " a101c ")
check "lowercase and spaces still find the route" "$out" "Total distance: 14"

# ---- Test map with shortcuts, to prove it picks the SHORTEST path, not the first one ----
tmp=$(mktemp -d)
cp "$here/ShortestPath" "$here/roomListNumbered.txt" "$here/data.txt" "$tmp"
echo "0 7 10" >> "$tmp/data.txt"   # shortcut A100 <-> A101H, distance 10 (hallway way is 35)
echo "2 5 1"  >> "$tmp/data.txt"   # shortcut A101A <-> A101D, distance 1 (hallway way is 15)

out=$(run_route "$tmp" A100 A101H)
check "takes the shortcut A100 to A101H (10, not 35)" "$out" "Total distance: 10"
check "shortcut route goes straight there" "$out" "A100 --> A101H"

out=$(run_route "$tmp" A100 A101D)
check "mixes hallway and shortcut (A100 to A101D is 6)" "$out" "A100 --> A101 --> A101A --> A101D"
check "mixed route distance is 6" "$out" "Total distance: 6"
rm -rf "$tmp"

echo
echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
