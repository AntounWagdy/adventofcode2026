import pytest

from utils.testing import input_path, load_solution

solution = load_solution(__file__)
INPUT_PATH = input_path(__file__)
EXPECTED_PART_1 = 7987654246
EXPECTED_PART_2 = 8697144750


@pytest.fixture(scope="module")
def result():
    return solution.solve_file(INPUT_PATH)


def test_part_1(result):
    assert result[0] == EXPECTED_PART_1


def test_part_2(result):
    assert result[1] == EXPECTED_PART_2
