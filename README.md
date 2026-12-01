# Advent of Code 2026

My solutions to [Advent of Code 2026](https://adventofcode.com/2026), implemented primarily in **C++17 and Python**.

The goal is to solve each daily challenge with clean, efficient, and readable code while exploring different algorithms, data structures, and problem-solving techniques.

## Repository Structure

```text
.
├── day01/
│   ├── input.txt
│   ├── day01.cpp
│   ├── day01.hpp
│   ├── day01.py
│   ├── test_day01.cpp
│   └── test_day01.py
├── day02/
│   ├── input.txt
│   ├── day02.cpp
│   ├── day02.hpp
│   └── test_day02.cpp
├── ...
├── utils/
│   ├── io.hpp / io.py
│   ├── grid.hpp / grid.py
│   ├── string.hpp
│   └── testing.hpp / testing.py
├── conftest.py
├── Makefile
└── README.md
```

Each solution exposes its solver through functions (in `dayXX.hpp` for C++ and as importable
functions in `dayXX.py` for Python) so the tests can check the returned results directly.
The normal program entry points still print the original output, including any debug output.

## Shared Utilities

Common helpers live in `utils/`:

- `io.hpp` / `io.py` — input-path handling, opening files, and reading lines, tokens, numbers, and sections.
- `grid.hpp` / `grid.py` — 4-direction grid helpers, bounds checks, and multi-source BFS.
- `string.hpp` — string trimming helpers.
- `testing.hpp` / `testing.py` — shared helpers for locating `input.txt` and loading Python solutions in tests.

Each day's C++ header follows the same general shape: `loadInput`/parsing helpers, solver
functions, and a `solveFile(path)` wrapper returning a `DayXXResult` (or the result type for
days with custom output).

## Testing

### Prerequisites

- Python 3 with `pytest`
- Required Python libraries: `numpy`, `scipy` (day 07), and `python-sat` (day 09)
- `g++` with C++17 support and GoogleTest (`libgtest-dev` / `gtest`)

### Run all tests from the project root

```bash
# Run both the Python and C++ test suites
make test

# Run only all pytest tests (all days)
make test-py
# or directly:
python3 -m pytest

# Run only all C++ GoogleTest tests (all days)
make test-cpp
```

`make test-cpp` compiles each `dayXX/dayXX.cpp` together with its `dayXX/test_dayXX.cpp`
into `build/` using `-DUNIT_TEST` (which omits the solution's `main`) and runs every gtest
binary. `make clean` removes the `build/` directory.
