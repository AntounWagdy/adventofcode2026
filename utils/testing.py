import importlib.util
from pathlib import Path


def input_path(test_file):
    return Path(test_file).resolve().with_name("input.txt")


def load_solution(test_file):
    test_path = Path(test_file).resolve()
    day_dir = test_path.parent
    solution_path = day_dir / f"{day_dir.name}.py"

    spec = importlib.util.spec_from_file_location(
        f"{day_dir.name}_solution", solution_path
    )
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module
