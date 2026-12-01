#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day01.hpp"

static const long long kExpectedPart1 = 125968030;
static const long long kExpectedPart2 = 40129375;

TEST(Day01, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day01, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
