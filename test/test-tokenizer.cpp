#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "tokenizer.h"


namespace
{

    std::string typeName(TokenType type)
    {
        switch (type)
        {
        case TokenType::Number:
            return "Number";
        case TokenType::String:
            return "String";
        case TokenType::Bool:
            return "Bool";
        case TokenType::Date:
            return "Date";
        case TokenType::Operator:
            return "Operator";
        case TokenType::Function:
            return "Function";
        case TokenType::Address:
            return "Address";
        case TokenType::LeftParen:
            return "LeftParen";
        case TokenType::RightParen:
            return "RightParen";
        case TokenType::Semicolon:
            return "Semicolon";
        }
        return "?";
    }

    std::string describe(const std::vector<Token> &tokens)
    {
        std::string result;
        for (const Token &token : tokens)
        {
            if (!result.empty())
                result += ' ';
            result += typeName(token.type) + "(" + token.text + ")";
        }
        return result;
    }

} // namespace

TEST_CASE("tokenize: number, operator, number")
{
    REQUIRE(describe(tokenize("1+2")) == "Number(1) Operator(+) Number(2)");
}

TEST_CASE("tokenize: multi-digit numbers are one token")
{
    REQUIRE(describe(tokenize("12+34")) == "Number(12) Operator(+) Number(34)");
}

TEST_CASE("tokenize: spaces are skipped")
{
    REQUIRE(describe(tokenize("1 + 2")) == "Number(1) Operator(+) Number(2)");
}

TEST_CASE("tokenize: decimal number")
{
    REQUIRE(describe(tokenize("1.5*2")) == "Number(1.5) Operator(*) Number(2)");
}

TEST_CASE("tokenize: parentheses")
{
    REQUIRE(describe(tokenize("(1+2)")) ==
            "LeftParen(() Number(1) Operator(+) Number(2) RightParen())");
}

TEST_CASE("tokenize: address")
{
    REQUIRE(describe(tokenize("C32")) == "Address(C32)");
}

TEST_CASE("tokenize: address with several letters")
{
    REQUIRE(describe(tokenize("ABC5")) == "Address(ABC5)");
}

TEST_CASE("tokenize: address is case-insensitive")
{
    REQUIRE(describe(tokenize("a1")) == "Address(A1)");
}

TEST_CASE("tokenize: function name before a parenthesis")
{
    REQUIRE(describe(tokenize("IF(")) == "Function(IF) LeftParen(()");
}

TEST_CASE("tokenize: booleans")
{
    REQUIRE(describe(tokenize("TRUE")) == "Bool(TRUE)");
    REQUIRE(describe(tokenize("false")) == "Bool(FALSE)");
}

TEST_CASE("tokenize: bool followed by digits is an address")
{
    REQUIRE(describe(tokenize("TRUE67")) == "Address(TRUE67)");
    REQUIRE(describe(tokenize("FALSE86")) == "Address(FALSE86)");
}

TEST_CASE("tokenize: an unknown word is an error")
{
    REQUIRE_THROWS_AS(tokenize("hello"), std::invalid_argument);
}

TEST_CASE("tokenize: letters, digits, letters is an error")
{
    REQUIRE_THROWS_AS(tokenize("A1B"), std::invalid_argument);
}

TEST_CASE("tokenize: a whole formula body")
{
    REQUIRE(describe(tokenize("IF(A1; 1/A1; B2) + B3 * 10")) ==
            "Function(IF) LeftParen(() Address(A1) Semicolon(;) Number(1) Operator(/) Address(A1) Semicolon(;) Address(B2) RightParen()) Operator(+) Address(B3) Operator(*) Number(10)");
}

TEST_CASE("tokenize: a valid date")
{
    REQUIRE(describe(tokenize("2022-10-01")) == "Date(2022-10-01)");
}

TEST_CASE("tokenize: date-like text that is subtraction")
{
    REQUIRE(describe(tokenize("2022-10-011")) ==
            "Number(2022) Operator(-) Number(10) Operator(-) Number(011)");
    REQUIRE(describe(tokenize("32022-10-01")) ==
            "Number(32022) Operator(-) Number(10) Operator(-) Number(01)");
}

TEST_CASE("tokenize: month out of range is not a date")
{
    REQUIRE(describe(tokenize("2022-00-10")) ==
            "Number(2022) Operator(-) Number(00) Operator(-) Number(10)");
    REQUIRE(describe(tokenize("2022-13-01")) ==
            "Number(2022) Operator(-) Number(13) Operator(-) Number(01)");
}

TEST_CASE("tokenize: day out of range is not a date")
{
    REQUIRE(describe(tokenize("2022-10-00")) ==
            "Number(2022) Operator(-) Number(10) Operator(-) Number(00)");
    REQUIRE(describe(tokenize("2022-04-31")) ==
            "Number(2022) Operator(-) Number(04) Operator(-) Number(31)");
}

TEST_CASE("tokenize: leap years")
{
    REQUIRE(describe(tokenize("2024-02-29")) == "Date(2024-02-29)");
    REQUIRE(describe(tokenize("2000-02-29")) == "Date(2000-02-29)");
    REQUIRE(describe(tokenize("2023-02-29")) ==
            "Number(2023) Operator(-) Number(02) Operator(-) Number(29)");
    REQUIRE(describe(tokenize("1900-02-29")) ==
            "Number(1900) Operator(-) Number(02) Operator(-) Number(29)");
}

TEST_CASE("tokenize: month lengths around July and August")
{
    REQUIRE(describe(tokenize("2022-07-31")) == "Date(2022-07-31)");
    REQUIRE(describe(tokenize("2022-08-31")) == "Date(2022-08-31)");
    REQUIRE(describe(tokenize("2022-09-31")) ==
            "Number(2022) Operator(-) Number(09) Operator(-) Number(31)");
}

TEST_CASE("tokenize: string in quotes")
{
    REQUIRE(describe(tokenize("\"hello world\"")) == "String(hello world)");
}

TEST_CASE("tokenize: semicolon inside a string stays in the string")
{
    REQUIRE(describe(tokenize("\"hi;there\"")) == "String(hi;there)");
}

TEST_CASE("tokenize: empty string")
{
    REQUIRE(describe(tokenize("\"\"")) == "String()");
}

TEST_CASE("tokenize: string without closing quote is an error")
{
    REQUIRE_THROWS_AS(tokenize("\"abc"), std::invalid_argument);
}
