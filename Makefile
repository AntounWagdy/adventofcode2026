CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2
PYTHON ?= python3

GTEST_CFLAGS ?= $(shell pkg-config --cflags gtest 2>/dev/null)
GTEST_LIBS ?= $(shell pkg-config --libs gtest_main gtest 2>/dev/null || echo -lgtest -lgtest_main)

BUILD_DIR := build

.PHONY: test test-py test-cpp clean

test:
	@set +e; \
	$(MAKE) --no-print-directory test-py; py_status=$$?; \
	$(MAKE) --no-print-directory test-cpp; cpp_status=$$?; \
	if [ $$py_status -ne 0 ] || [ $$cpp_status -ne 0 ]; then \
		echo "Tests failed (Python status: $$py_status, C++ status: $$cpp_status)"; \
		exit 1; \
	else \
		echo "All cpp and python tests succeeded."; \
	fi

test-py:
	$(PYTHON) -m pytest

test-cpp:
	@set -e; \
	mkdir -p $(BUILD_DIR); \
	for test in day*/test_day*.cpp; do \
		day=$$(dirname "$$test"); \
		name=$$(basename "$$test" .cpp); \
		solution="$$day/$$(basename "$$day").cpp"; \
		bin="$(BUILD_DIR)/$$name"; \
		echo "Building $$bin"; \
		$(CXX) $(CXXFLAGS) $(GTEST_CFLAGS) -DUNIT_TEST "$$solution" "$$test" $(GTEST_LIBS) -pthread -o "$$bin"; \
		echo "Running $$bin"; \
		"./$$bin"; \
	done

clean:
	rm -rf $(BUILD_DIR)
