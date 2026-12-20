#include "calculator.h"
#include "tokenizer.h"
#include "parser.h"

double calculate(const std::string &expression)
{
    std::vector<Token> tokens = tokenize(expression);
    Parser parser(tokens);
    std::unique_ptr<Node> root = parser.parse();
    return root->evaluate();
}