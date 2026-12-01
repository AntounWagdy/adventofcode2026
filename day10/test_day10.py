import pytest

from utils.testing import input_path, load_solution

solution = load_solution(__file__)
INPUT_PATH = input_path(__file__)
EXPECTED_PART_1 = 36480204800
EXPECTED_PART_2 = 725529600


@pytest.fixture(scope="module")
def result():
    return solution.solve_file(INPUT_PATH)


def test_part_1(result):
    assert result[1] == EXPECTED_PART_1


def test_part_2(result):
    assert result[2] == EXPECTED_PART_2
