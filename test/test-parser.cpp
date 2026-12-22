#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
#include "parser.h"
#include "table.h"

namespace
{
    Value evaluateTokens(const std::vector<Token> &tokens)
    {
        Parser parser(tokens);
        Table table;
        return parser.parse()->evaluate(table);
    }
}

TEST_CASE("parser: precedence") // 1 + 2 * 3
{
    std::vector<Token> tokens = {
        {TokenType::Number, "1"}, {TokenType::Operator, "+"}, {TokenType::Number, "2"}, {TokenType::Operator, "*"}, {TokenType::Number, "3"}};
    REQUIRE(evaluateTokens(tokens).toNumber() == 7);
}

TEST_CASE("parser: missing closing parenthesis") // ( 1 + 2
{
    std::vector<Token> tokens = {
        {TokenType::LeftParen, "("}, {TokenType::Number, "1"}, {TokenType::Operator, "+"}, {TokenType::Number, "2"}};
    REQUIRE_THROWS_AS(evaluateTokens(tokens), std::invalid_argument);
}

TEST_CASE("parser: leftover token") // 1 2
{
    std::vector<Token> tokens = {{TokenType::Number, "1"}, {TokenType::Number, "2"}};
    REQUIRE_THROWS_AS(evaluateTokens(tokens), std::invalid_argument);
}