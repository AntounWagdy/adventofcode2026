from collections import deque

DIRS4 = ((-1, 0), (1, 0), (0, -1), (0, 1))


def in_bounds(r, c, height, width):
    return 0 <= r < height and 0 <= c < width


def neighbors4(r, c, height, width):
    for dr, dc in DIRS4:
        nr, nc = r + dr, c + dc
        if in_bounds(nr, nc, height, width):
            yield nr, nc


def grid_bfs(height, width, starts, passable):
    distances = {}
    queue = deque()

    for r, c in starts:
        if not in_bounds(r, c, height, width):
            continue
        if (r, c) in distances or not passable(r, c):
            continue
        distances[(r, c)] = 0
        queue.append((r, c))

    while queue:
        r, c = queue.popleft()
        for nr, nc in neighbors4(r, c, height, width):
            if (nr, nc) in distances or not passable(nr, nc):
                continue
            distances[(nr, nc)] = distances[(r, c)] + 1
            queue.append((nr, nc))

    return distances
