#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day12.hpp"

static const long long kExpectedPart1 = 990240950358056;

TEST(Day12, Part1)
{
    auto result = solveFile(testInputPath(__FILE__), 9);
    EXPECT_EQ(result, kExpectedPart1);
}
