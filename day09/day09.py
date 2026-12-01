#!/usr/bin/env python3
"""AoC 2026 Day 9: Peaceful Parlor.  Usage: python day09.py input.txt
Part 2 needs: pip install python-sat
"""
import sys
from itertools import combinations
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from pysat.solvers import Solver

from utils.io import input_path, read_tokens

U, R, D, L = 1, 2, 4, 8
SHAPES = {'|': U | D, '-': L | R, 'F': D | R, '7': D | L, 'L': U | R, 'J': U | L}
COST = {U | D: 2, L | R: 3, D | R: 5, D | L: 7, U | R: 11, U | L: 13}
DIRS = ((U, -1, 0, D), (R, 0, 1, L), (D, 1, 0, U), (L, 0, -1, R))


def part1(grid):
    """Constraint propagation: shrink each cell's set of possible shapes."""
    h, w = len(grid), len(grid[0])
    dom = {(r, c): {SHAPES[ch]} if ch in SHAPES else set(COST)
           for r, row in enumerate(grid) for c, ch in enumerate(row) if ch != '#'}
    todo = set(dom)
    while todo:
        r, c = todo.pop()
        keep = dom[r, c]
        for bit, dr, dc, opp in DIRS:
            nb = dom.get((r + dr, c + dc))  # None = wall or off the board
            allowed = {False} if nb is None else {bool(s & opp) for s in nb}
            keep = {s for s in keep if bool(s & bit) in allowed}
        if keep != dom[r, c]:
            if not keep:
                raise ValueError(f"contradiction at row {r}, column {c}")
            dom[r, c] = keep
            todo.update(p for _, dr, dc, _ in DIRS if (p := (r + dr, c + dc)) in dom)
    return sum(COST[next(iter(s))] * (1 + r + 1000 * c)
               for (r, c), s in dom.items() if len(s) == 1)


def part2(grid):
    """SAT on grid edges; cut clauses are added until there is only one loop."""
    cells = {(r, c): ch for r, row in enumerate(grid)
             for c, ch in enumerate(row) if ch != '#'}
    inc = {p: {} for p in cells}  # cell -> {direction bit: edge variable}
    ends = {}                     # edge variable -> (cell, cell)
    for r, c in cells:
        for bit, dr, dc, opp in ((R, 0, 1, L), (D, 1, 0, U)):
            q = (r + dr, c + dc)
            if q in cells:
                v = len(ends) + 1
                ends[v] = ((r, c), q)
                inc[r, c][bit] = inc[q][opp] = v

    with Solver(name='cadical153') as solver:
        for p, ch in cells.items():
            es = list(inc[p].values())
            if len(es) < 2:
                raise ValueError(f"dead end at {p}")
            for three in combinations(es, 3):         # at most 2
                solver.add_clause([-v for v in three])
            for rest in combinations(es, len(es) - 1):  # at least 2
                solver.add_clause(list(rest))
            if ch in SHAPES:
                for bit in (U, R, D, L):
                    if SHAPES[ch] & bit:
                        if bit not in inc[p]:
                            raise ValueError(f"trace at {p} hits a wall")
                        solver.add_clause([inc[p][bit]])
                    elif bit in inc[p]:
                        solver.add_clause([-inc[p][bit]])

        rounds = 0
        while solver.solve():
            rounds += 1
            on = {v for v in solver.get_model() if v > 0}
            seen, loops = set(), []
            for start in cells:
                if start in seen:
                    continue
                seen.add(start)
                comp, stack = {start}, [start]
                while stack:
                    p = stack.pop()
                    for v in inc[p].values():
                        if v in on:
                            for q in ends[v]:
                                if q not in seen:
                                    seen.add(q)
                                    comp.add(q)
                                    stack.append(q)
                loops.append(comp)
            if len(loops) == 1:
                return sum(COST[sum(b for b, v in inc[r, c].items() if v in on)]
                           * (1 + r + 1000 * c) for r, c in cells)
            print(f"round {rounds}: {len(loops)} loops", file=sys.stderr)
            for comp in loops:  # every group of cells must connect to the outside
                solver.add_clause([v for p in comp for v in inc[p].values()
                                   if (ends[v][0] in comp) != (ends[v][1] in comp)])
    raise ValueError("no single-loop solution")


def load(path="input.txt"):
    return read_tokens(path)


def solve_file(path="input.txt"):
    board = load(path)
    return part1(board), part2(board)


def main():
    part1_answer, part2_answer = solve_file(input_path())
    print("Part 1:", part1_answer)
    print("Part 2:", part2_answer)


if __name__ == '__main__':
    main()