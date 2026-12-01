import pytest

from utils.testing import input_path, load_solution

solution = load_solution(__file__)
INPUT_PATH = input_path(__file__)
EXPECTED_PART_1 = 14666648
EXPECTED_PART_2 = 242697312013440


@pytest.fixture(scope="module")
def result():
    return solution.solve_file(INPUT_PATH)


def test_part_1(result):
    assert result["part1"] == EXPECTED_PART_1


def test_part_2(result):
    assert result["part2"] == EXPECTED_PART_2
