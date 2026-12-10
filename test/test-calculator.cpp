#include <catch2/catch_test_macros.hpp>
#include "calculator.h"

TEST_CASE("evaluate adds two numbers")
{
    REQUIRE(evaluate("1+2") == 3);
}