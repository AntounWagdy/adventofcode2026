import collections
import heapq
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from utils.grid import grid_bfs
from utils.io import input_path, read_text


def load(txt, N):
    """Parse 'Room "x":' blocks -> {name: (recursive_map_rows, mundane_maze_rows)}"""
    txt = txt.replace('\r\n', '\n').replace('\r', '\n')   # Windows line endings
    txt = txt.rstrip('\n') + '\n'                          # guarantee trailing newline
    rooms = {}
    pat = r'Room "(.)":\n\n((?:.+\n){%d})\n((?:.+\n){%d})' % (N, N)
    for m in re.finditer(pat, txt):
        rooms[m.group(1)] = (
            m.group(2).split('\n')[:N],
            m.group(3).split('\n')[:N],
        )
    # sanity check: every room name used in any map must have been parsed
    used = {ch for maps, _ in rooms.values() for row in maps for ch in row}
    missing = used - rooms.keys()
    if missing:
        raise ValueError(f"Rooms referenced but not parsed: {missing}")
    return rooms


def doorway_positions(N):
    mid = N // 2
    return {
        'T': (0, mid),
        'B': (N - 1, mid),
        'L': (mid, 0),
        'R': (mid, N - 1),
    }


def build_room_table(maze, N, P):
    """Level 0: BFS between the four doorways of one room."""
    table = {}
    passable = lambda r, c: maze[r][c] == '.'
    for x, start in P.items():
        if maze[start[0]][start[1]] != '.':
            continue

        dist = grid_bfs(N, N, [start], passable)
        for y, target in P.items():
            if x != y and target in dist:
                table[((x, 0), (y, 0))] = dist[target]

    return table


def build_level_graph(recursive_map, prev, N):
    """Build the doorway graph for one block at a higher level."""
    adj = collections.defaultdict(list)
    present = set()

    for r in range(N):
        for c in range(N):
            t = recursive_map[r][c]    # type of the sub-block at this position
            for (a, b), d in prev[t].items():     # edges inside the sub-block
                adj[(r, c) + a].append(((r, c) + b, d))
                present.add((r, c) + a)
                present.add((r, c) + b)

    # Edges between neighbouring sub-blocks: cost 1, same index
    for (r, c, s, i) in list(present):
        if s == 'R' and (r, c + 1, 'L', i) in present:
            a, b = (r, c, 'R', i), (r, c + 1, 'L', i)
            adj[a].append((b, 1))
            adj[b].append((a, 1))
        if s == 'B' and (r + 1, c, 'T', i) in present:
            a, b = (r, c, 'B', i), (r + 1, c, 'T', i)
            adj[a].append((b, 1))
            adj[b].append((a, 1))

    return adj, present


def on_outer_edge(p, N):
    r, c, s, _ = p
    return (
        (s == 'T' and r == 0)
        or (s == 'B' and r == N - 1)
        or (s == 'L' and c == 0)
        or (s == 'R' and c == N - 1)
    )


def port_id(p, N, ports_per_side):
    """New block's port: (side, index along its edge)."""
    r, c, s, i = p
    return (s, (c if s in 'TB' else r) * ports_per_side + i)


def build_level_table(recursive_map, prev, N, ports_per_side):
    """Compressed port-to-port distances for one block at a higher level."""
    adj, present = build_level_graph(recursive_map, prev, N)
    table = {}

    for src in (p for p in present if on_outer_edge(p, N)):
        dist = {src: 0}
        heap = [(0, src)]

        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u]:
                continue
            for v, w in adj.get(u, ()):
                if v not in dist or d + w < dist[v]:
                    dist[v] = d + w
                    heapq.heappush(heap, (d + w, v))

        for t, dv in dist.items():
            if t != src and on_outer_edge(t, N):
                table[(port_id(src, N, ports_per_side),
                       port_id(t, N, ports_per_side))] = dv

    return table


def shortest_left_to_right(prev, top):
    return min(
        d
        for (a, b), d in prev[top].items()
        if a[0] == 'L' and b[0] == 'R'
    )


def solve(rooms, N, top, levels):
    P = doorway_positions(N)

    # ---- Level 0: one room. BFS between its 4 doorways ----
    prev = {
        k: build_room_table(maze, N, P)
        for k, (_, maze) in rooms.items()
    }
    recursive_maps = {k: v[0] for k, v in rooms.items()}

    # ---- Build level k from level k-1 ----
    for lvl in range(1, levels + 1):
        ports_per_side = N ** (lvl - 1)
        out = {}

        for X in rooms:
            if lvl == levels and X != top:
                continue              # last level: only the top room is needed

            out[X] = build_level_table(
                recursive_maps[X],
                prev,
                N,
                ports_per_side,
            )

        prev = out

        # ---- debug print: how many port pairs are stored at this level ----
        if lvl <= 2:
            print(
                'level', lvl,
                {k: len(v) for k, v in out.items()},
                file=sys.stderr,
            )
        else:
            print(
                'level', lvl,
                sum(len(v) for v in out.values()),
                file=sys.stderr,
            )

    return shortest_left_to_right(prev, top)


def load_input(path="input.txt", N=19):
    return load(read_text(path), N)


def solve_file(path="input.txt", N=19, top='T', levels=9):
    return solve(load_input(path, N), N, top, levels)


def main():
    print(solve_file(input_path(), 19, 'T', 9))   # start map + 8 expansions


if __name__ == '__main__':
    main()
