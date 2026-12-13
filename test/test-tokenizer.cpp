#include <catch2/catch_test_macros.hpp>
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