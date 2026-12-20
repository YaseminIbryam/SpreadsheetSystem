#pragma once
#include <vector>
#include "tokenizer.h"
#include "node.h"

class Parser
{
private:
    const std::vector<Token> tokens;
    std::size_t pos = 0;

    // Token peek() const;
    std::unique_ptr<Node> parseExpression(); // + -
    std::unique_ptr<Node> parseTerm(); // * /
    std::unique_ptr<Node> parsePower(); // ^
    std::unique_ptr<Node> parseUnary(); // главно за -, като например 2*-3(но и +, защото -+-+ работи в excel)
    std::unique_ptr<Node> parsePrimary(); // число

public:
    Parser(const std::vector<Token>& tokens);
    std::unique_ptr<Node> parse();
};