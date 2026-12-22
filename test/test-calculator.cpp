#include <catch2/catch_test_macros.hpp>
#include "calculator.h"

TEST_CASE("calculate: a single number")
{
    REQUIRE(calculate("5").toNumber() == 5);
}

TEST_CASE("calculate: sum of products")
{
    REQUIRE(calculate("2*3+4").toNumber() == 10);
    REQUIRE(calculate("2*3+4*5").toNumber() == 26);
    REQUIRE(calculate("1+2+3").toNumber() == 6);
}

TEST_CASE("calculate: precedence and parentheses")
{
    REQUIRE(calculate("1+2*3").toNumber() == 7);
    REQUIRE(calculate("(1+2)*3").toNumber() == 9);
}

TEST_CASE("calculate: left associativity")
{
    REQUIRE(calculate("10-4-3").toNumber() == 3);
    REQUIRE(calculate("8/2/2").toNumber() == 2);
    REQUIRE(calculate("2^3^2").toNumber() == 64);
}

TEST_CASE("calculate: unary operators")
{
    REQUIRE(calculate("-5").toNumber() == -5);
    REQUIRE(calculate("+5").toNumber() == 5);
    REQUIRE(calculate("2*-3").toNumber() == -6);
    REQUIRE(calculate("-2^2").toNumber() == 4);
    REQUIRE(calculate("--5").toNumber() == 5);
    REQUIRE(calculate("-+-+5").toNumber() == 5);
}

TEST_CASE("calculate: power")
{
    REQUIRE(calculate("2^3").toNumber() == 8);
    REQUIRE(calculate("4^0.5").toNumber() == 2);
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

// TEST_CASE("calculate: comparison operators")
// {
//     REQUIRE(calculate("1<2").toBool() == true);
//     REQUIRE(calculate("2<1").toBool() == false);
//     REQUIRE(calculate("2>1").toBool() == true);
//     REQUIRE(calculate("2=2").toBool() == true);
//     REQUIRE(calculate("2!=2").toBool() == false);
//     REQUIRE(calculate("1+1=2").toBool() == true);
// }

// TEST_CASE("calculate: literals of every type")
// {
//     REQUIRE(calculate("\"hello\"").toString() == "hello");
//     REQUIRE(calculate("TRUE").toBool() == true);
//     REQUIRE(calculate("false").toBool() == false);
//     REQUIRE(calculate("2022-10-01").toDate().days == 19266);
// }

// TEST_CASE("calculate: comparing different types")
// {
//     REQUIRE(calculate("\"a\" = \"A\"").toBool() == true);
//     REQUIRE(calculate("5 < \"a\"").toBool() == true);
//     REQUIRE(calculate("\"a\" < TRUE").toBool() == true);
// }

// TEST_CASE("calculate: arithmetic converts types")
// {
//     REQUIRE(calculate("TRUE + 1").toNumber() == 2);
//     REQUIRE(calculate("\"5\" + 1").toNumber() == 6);
//     REQUIRE(calculate("\"abc\" + 1").toNumber() == 1);
//     REQUIRE(calculate("\"123abc\" * 3").toNumber() == 369);
// }