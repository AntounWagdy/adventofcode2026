#include <gtest/gtest.h>

#include "../utils/testing.hpp"
#include "day08.hpp"

static const std::string kExpectedPart1 = "pqrpnrkjpnhgkjpq";
static const std::string kExpectedPart2 = "rhgkkrnhgkjpqrhg";

TEST(Day08, Part1)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part1, kExpectedPart1);
}

TEST(Day08, Part2)
{
    auto result = solveFile(testInputPath(__FILE__));
    EXPECT_EQ(result.part2, kExpectedPart2);
}
