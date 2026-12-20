#include <catch2/catch_test_macros.hpp>
#include "calculator.h"

TEST_CASE("calculate: a single number")
{
    REQUIRE(calculate("5") == 5);
}

TEST_CASE("calculate: sum of products")
{
    REQUIRE(calculate("2*3+4") == 10);
    REQUIRE(calculate("2*3+4*5") == 26);
    REQUIRE(calculate("1+2+3") == 6);
}

TEST_CASE("calculate: precedence and parentheses")
{
    REQUIRE(calculate("1+2*3") == 7);
    REQUIRE(calculate("(1+2)*3") == 9);
}

TEST_CASE("calculate: left associativity")
{
    REQUIRE(calculate("10-4-3") == 3);
    REQUIRE(calculate("8/2/2") == 2);
    REQUIRE(calculate("2^3^2") == 64);
}

TEST_CASE("calculate: unary operators")
{
    REQUIRE(calculate("-5") == -5);
    REQUIRE(calculate("+5") == 5);
    REQUIRE(calculate("2*-3") == -6);
    REQUIRE(calculate("-2^2") == 4);
    REQUIRE(calculate("--5") == 5);
    REQUIRE(calculate("-+-+5") == 5);
}

TEST_CASE("calculate: power")
{
    REQUIRE(calculate("2^3") == 8);
    REQUIRE(calculate("4^0.5") == 2);
}

TEST_CASE("calculate: malformed input throws")
{
    REQUIRE_THROWS_AS(calculate("1+"), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("(1+2"), std::invalid_argument);
    REQUIRE_THROWS_AS(calculate("1 2"), std::invalid_argument);
}

TEST_CASE("calculate: division by zero throws")
{
    REQUIRE_THROWS_AS(calculate("1/0"), std::runtime_error);
}

TEST_CASE("calculate: invalid power throws")
{
    REQUIRE_THROWS_AS(calculate("(-8)^0.5"), std::runtime_error);
}