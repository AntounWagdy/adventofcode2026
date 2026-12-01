from utils.testing import input_path, load_solution

solution = load_solution(__file__)
INPUT_PATH = input_path(__file__)
EXPECTED_PART_1 = 990240950358056


def test_part_1():
    result = solution.solve_file(INPUT_PATH)
    assert result == EXPECTED_PART_1
