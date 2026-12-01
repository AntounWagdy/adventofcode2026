import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from collections import Counter
from math import prod

from utils.io import input_path, read_lines


def solve(data):
    common_3 = Counter(data).most_common()[0:3]
    least_3 = Counter(data).most_common()[:-4:-1]

    part1 = prod(int(item) for item, _ in common_3)
    part2 = prod(int(item) for item, _ in least_3)

    return part1, part2


def solve_file(path="input.txt"):
    return solve(read_lines(path))


def main():
    part1, part2 = solve_file(input_path())
    print(part1)
    print(part2)


if __name__ == "__main__":
    main()
