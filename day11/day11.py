import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))

from utils.io import input_path, read_lines

INPUT_FILE = "input.txt"

# ==========================================
# Parse input
# ==========================================

pattern = re.compile(
    r"acc = (?:acc \+ (-?\d+)|(-?\d+) - acc)"
    r"(?: if acc ([<>]) (-?\d+))?"
)


def load_input(path=INPUT_FILE):
    instructions = []

    for line in read_lines(path):
        line = line.strip()

        if not line:
            continue

        match = pattern.fullmatch(line)

        if not match:
            raise ValueError(f"Invalid instruction: {line}")

        add, subtract, operator, threshold = match.groups()

        if add is not None:
            operation = ("add", int(add))
        else:
            operation = ("subtract", int(subtract))

        condition = None

        if operator is not None:
            condition = (operator, int(threshold))

        instructions.append((operation, condition))

    return instructions


# ==========================================
# PART 1: Forward execution
# ==========================================

def solve_part1(instructions):
    acc = 2026

    for operation, condition in instructions:
        # Evaluate condition before executing
        if condition is not None:
            operator, threshold = condition

            if operator == "<" and not acc < threshold:
                continue

            if operator == ">" and not acc > threshold:
                continue

        operation_type, value = operation

        if operation_type == "add":
            acc += value
        else:
            acc = value - acc

    return acc


# ==========================================
# PART 2: Reverse execution using intervals
# ==========================================

def normalize(intervals):
    """Merge overlapping or adjacent intervals."""
    intervals.sort()
    result = []

    for a, b in intervals:
        if result and a <= result[-1][1] + 1:
            result[-1][1] = max(result[-1][1], b)
        else:
            result.append([a, b])

    return result


def intersect(intervals, lo=None, hi=None):
    """Intersect intervals with [lo, hi]."""
    result = []

    for a, b in intervals:
        if lo is not None:
            a = max(a, lo)

        if hi is not None:
            b = min(b, hi)

        if a <= b:
            result.append([a, b])

    return result


def solve_part2(instructions):
    # We need every starting value that produces 2026.
    targets = [[2026, 2026]]

    # Process instructions in reverse order.
    for operation, condition in reversed(instructions):
        operation_type, value = operation

        # Reverse the operation.
        if operation_type == "add":
            transformed = [
                [a - value, b - value]
                for a, b in targets
            ]
        else:
            transformed = [
                [value - b, value - a]
                for a, b in targets
            ]

        # No condition: every input executes the operation.
        if condition is None:
            targets = normalize(transformed)
            continue

        operator, threshold = condition

        # Inputs where the operation executes.
        if operator == "<":
            executed = intersect(transformed, hi=threshold - 1)
            # Inputs where the operation is skipped.
            skipped = intersect(targets, lo=threshold)
        else:
            executed = intersect(transformed, lo=threshold + 1)
            skipped = intersect(targets, hi=threshold)

        # Combine both possible paths.
        targets = normalize(executed + skipped)

    # Count all integers in the resulting intervals.
    answer = sum(b - a + 1 for a, b in targets)

    return answer, targets


# ==========================================
# Run both parts
# ==========================================

def solve(instructions):
    part1 = solve_part1(instructions)
    part2, intervals = solve_part2(instructions)

    return {
        "instructions": len(instructions),
        "part1": part1,
        "part2": part2,
        "intervals": intervals,
    }


def solve_file(path=INPUT_FILE):
    return solve(load_input(path))


def main():
    result = solve_file(input_path())

    print("=" * 45)
    print(f"Instructions: {result['instructions']}")
    print("=" * 45)

    print(f"Part 1 answer: {result['part1']}")
    print(f"Part 2 answer: {result['part2']}")

    print(f"Part 2 intervals: {len(result['intervals'])}")
    print("=" * 45)


if __name__ == "__main__":
    main()
