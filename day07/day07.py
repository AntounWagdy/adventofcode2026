import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

import numpy as np
from scipy.sparse import lil_matrix
from scipy.sparse.linalg import lsqr

from utils.io import input_path, read_lines

INPUT_FILE = "input.txt"

absolute_re = re.compile(
    r"(\w+) is at (-?\d+),(-?\d+)"
)
offset_re = re.compile(
    r"(\w+) is ([+-]\d+),([+-]\d+) from (\w+)"
)
between_re = re.compile(
    r"(\w+) is between (\w+) and (\w+)"
)


def parse(lines):
    names = {}
    equations = []

    def get_id(name):
        if name not in names:
            names[name] = len(names)
        return names[name]

    for line in lines:
        line = line.strip()

        if not line:
            continue

        if m := absolute_re.fullmatch(line):
            a, x, y = m.groups()

            equations.append((
                [(get_id(a), 1)],
                int(x),
                int(y)
            ))

        elif m := offset_re.fullmatch(line):
            a, dx, dy, b = m.groups()

            equations.append((
                [(get_id(a), 1), (get_id(b), -1)],
                int(dx),
                int(dy)
            ))

        elif m := between_re.fullmatch(line):
            a, b, c = m.groups()

            equations.append((
                [
                    (get_id(a), 2),
                    (get_id(b), -1),
                    (get_id(c), -1)
                ],
                0,
                0
            ))

        else:
            raise ValueError(f"Unrecognized instruction: {line}")

    return names, equations


def build_system(names, equations):
    n = len(names)
    m = len(equations)

    A = lil_matrix((m, n), dtype=float)
    bx = np.zeros(m)
    by = np.zeros(m)

    for row, (terms, x, y) in enumerate(equations):
        for variable, coefficient in terms:
            A[row, variable] += coefficient

        bx[row] = x
        by[row] = y

    return A.tocsr(), bx, by


# Solve X and Y coordinates independently.
def solve_coordinates(rhs, A):
    result = lsqr(
        A,
        rhs,
        atol=1e-14,
        btol=1e-14,
        conlim=1e14,
        iter_lim=100000
    )

    coordinates = result[0]
    residual = np.linalg.norm(A @ coordinates - rhs)

    print(
        f"LSQR stop code: {result[1]}, "
        f"iterations: {result[2]}, "
        f"residual: {residual:.12g}"
    )

    if residual > 1e-4:
        raise RuntimeError(
            f"Equations are not sufficiently satisfied: {residual}"
        )

    return coordinates


def solve_file(path=INPUT_FILE):
    names, equations = parse(read_lines(path))
    A, bx, by = build_system(names, equations)

    x_coordinates = solve_coordinates(bx, A)
    y_coordinates = solve_coordinates(by, A)

    results = {}

    for target in ("SHOVEL", "X"):
        if target not in names:
            results[target] = None
        else:
            index = names[target]
            results[target] = (
                int(round(x_coordinates[index])),
                int(round(y_coordinates[index]))
            )

    return results


def format_location(result):
    if result is None:
        return "not found in input"
    x, y = result
    return f"{x},{y}"


def main():
    results = solve_file(input_path())

    for target in ("SHOVEL", "X"):
        if results[target] is None:
            print(f"{target}: not found in input")
        else:
            print(f"{target}: {format_location(results[target])}")


if __name__ == "__main__":
    main()
