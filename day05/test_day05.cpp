#include <gtest/gtest.h>

#include <cstdint>

#include "../utils/testing.hpp"
#include "day05.hpp"

static const std::uint64_t kExpectedPart1 = 16122;
static const std::uint64_t kExpectedPart2 = 41730060;

TEST(Day05, Part1)
{
    auto result = solvePart1(testInputPath(__FILE__));
    EXPECT_EQ(result, kExpectedPart1);
}

TEST(Day05, Part2)
{
    auto result = solvePart2(testInputPath(__FILE__));
    EXPECT_EQ(result, kExpectedPart2);
}
