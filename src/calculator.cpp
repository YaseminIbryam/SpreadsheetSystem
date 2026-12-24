#include "calculator.h"
#include "tokenizer.h"
#include "parser.h"

Value calculate(const std::string &expression, const Table &table)
{
    std::vector<Token> tokens = tokenize(expression);
    Parser parser(tokens);
    std::unique_ptr<Node> root = parser.parse();
    return root->evaluate(table);
}