#!/usr/bin/env python3
"""AoC 2026 Day 10: Robot movement.  Usage: python day10.py input.txt"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from heapq import heappop, heappush
from itertools import count
from math import inf

from utils.grid import grid_bfs
from utils.io import input_path, read_sections


DIRS = {
    'U': (-1, 0),
    'D': (1, 0),
    'L': (0, -1),
    'R': (0, 1)
}


def parse_region(lines):
    h = len(lines)
    w = max(map(len, lines))

    grid = [row.ljust(w, '#') for row in lines]

    robots = []
    shelters = []
    open_cells = set()

    for r in range(h):
        for c in range(w):
            cell = grid[r][c]
            p = r * w + c

            if cell in '.@S':
                open_cells.add(p)

            if cell == '@':
                robots.append(p)
            elif cell == 'S':
                shelters.append(p)

    if len(robots) != len(shelters):
        raise ValueError("Robot/shelter count mismatch")

    return grid, h, w, robots, shelters, open_cells


def _passable(open_cells, w):
    return lambda r, c: r * w + c in open_cells


# --------------------------------------------------
# PART 1: Independent robot movement
# --------------------------------------------------

def solve_part1(grid, h, w, robots, shelters, open_cells):
    passable = _passable(open_cells, w)

    costs = []

    for start in robots:
        sr, sc = divmod(start, w)
        dist = grid_bfs(h, w, [(sr, sc)], passable)
        costs.append([
            dist.get(divmod(shelter, w), inf)
            for shelter in shelters
        ])

    # Bitmask DP for minimum-cost assignment.
    dp = [inf] * (1 << len(robots))
    dp[0] = 0

    for mask in range(1 << len(robots)):
        i = mask.bit_count()

        if i == len(robots) or dp[mask] == inf:
            continue

        for j in range(len(robots)):
            if not (mask & (1 << j)):
                new_mask = mask | (1 << j)
                dp[new_mask] = min(
                    dp[new_mask],
                    dp[mask] + costs[i][j]
                )

    return dp[-1]


# --------------------------------------------------
# PART 2: Broadcast movement
# --------------------------------------------------

def solve_part2(grid, h, w, robots, shelters, open_cells):
    n = len(robots)
    size = h * w

    # Represent all robots using ONE Python integer.
    start = sum(1 << p for p in robots)

    shelter_mask = 0

    for p in shelters:
        shelter_mask |= 1 << p

    deltas = {
        'U': -w,
        'D': w,
        'L': -1,
        'R': 1
    }

    # Valid source positions for each direction.
    source_masks = {}

    for direction, delta in deltas.items():
        mask = 0

        for p in open_cells:
            target = p + delta

            if target in open_cells:
                if direction == 'L' and p % w == 0:
                    continue
                if direction == 'R' and p % w == w - 1:
                    continue

                mask |= 1 << p

        source_masks[direction] = mask

    # Multi-source BFS from all shelters.
    distances = [-1] * size
    shelter_points = [divmod(shelter, w) for shelter in shelters]
    bfs_dist = grid_bfs(h, w, shelter_points, _passable(open_cells, w))

    for (r, c), d in bfs_dist.items():
        distances[r * w + c] = d

    # Admissible A* heuristic.
    def heuristic(state):
        total = 0
        maximum = 0

        while state:
            bit = state & -state
            p = bit.bit_length() - 1
            state ^= bit

            d = distances[p]

            if d == -1:
                return inf

            total += d
            maximum = max(maximum, d)

        return max(maximum, (total + n - 1) // n)

    # Apply one broadcast instruction.
    def move(state, direction):
        delta = deltas[direction]

        movable = state & source_masks[direction]

        # Remove robots blocked by stationary robots.
        while True:
            stuck = state & ~movable

            if delta > 0:
                blocked = stuck >> delta
            else:
                blocked = stuck << (-delta)

            new_movable = movable & ~blocked

            if new_movable == movable:
                break

            movable = new_movable

        # Move all movable robots simultaneously.
        if delta > 0:
            moved = movable << delta
        else:
            moved = movable >> (-delta)

        return (state & ~movable) | moved

    # A* search.
    serial = count()
    best_g = {start: 0}

    heap = [(heuristic(start), 0, next(serial), start)]

    while heap:
        f, g, _, state = heappop(heap)

        if g != best_g.get(state):
            continue

        # All robots are on shelters.
        if state & ~shelter_mask == 0:
            return g

        for direction in DIRS:
            nxt = move(state, direction)

            if nxt == state:
                continue

            ng = g + 1

            if ng >= best_g.get(nxt, inf):
                continue

            hv = heuristic(nxt)

            if hv == inf:
                continue

            best_g[nxt] = ng

            heappush(heap, (ng + hv, ng, next(serial), nxt))

    return None


# --------------------------------------------------
# MAIN
# --------------------------------------------------

def load_input(path="input.txt"):
    return read_sections(path)


def solve(regions):
    part1 = 1
    part2 = 1
    results = []

    for lines in regions:
        grid, h, w, robots, shelters, open_cells = parse_region(lines)

        a = solve_part1(grid, h, w, robots, shelters, open_cells)
        b = solve_part2(grid, h, w, robots, shelters, open_cells)

        results.append((a, b))

        part1 *= a
        part2 *= b

    return results, part1, part2


def solve_file(path="input.txt"):
    return solve(load_input(path))


def main():
    results, part1, part2 = solve_file(input_path())

    for i, (a, b) in enumerate(results, 1):
        print(f"Region {i}: Part 1 = {a}, Part 2 = {b}")

    print("\nPart 1:", part1)
    print("Part 2:", part2)


if __name__ == "__main__":
    main()
