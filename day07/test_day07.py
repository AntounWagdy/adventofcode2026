import pytest

from utils.testing import input_path, load_solution

solution = load_solution(__file__)
INPUT_PATH = input_path(__file__)
EXPECTED_PART_1 = (19154, 14022)
EXPECTED_PART_2 = (11472, 12765)


@pytest.fixture(scope="module")
def results():
    return solution.solve_file(INPUT_PATH)


def test_part_1(results):
    assert results["SHOVEL"] == EXPECTED_PART_1


def test_part_2(results):
    assert results["X"] == EXPECTED_PART_2
