import sys
from pathlib import Path

DEFAULT_INPUT = "input.txt"


def input_path(argv=None, default=DEFAULT_INPUT):
    argv = sys.argv if argv is None else argv
    return argv[1] if len(argv) > 1 else default


def read_text(path=DEFAULT_INPUT):
    return Path(path).read_text()


def read_lines(path=DEFAULT_INPUT):
    return Path(path).read_text().splitlines()


def read_tokens(path=DEFAULT_INPUT):
    return Path(path).read_text().split()


def read_grid(path=DEFAULT_INPUT):
    return read_lines(path)


def read_sections(path=DEFAULT_INPUT):
    data = Path(path).read_text().strip()
    return [
        block.splitlines()
        for block in data.split("\n\n")
    ]
