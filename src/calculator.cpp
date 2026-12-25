#include "calculator.h"
#include "tokenizer.h"
#include "parser.h"



Value calculate(const std::string &expression, const Table &table)
{
    return buildTree(expression)->evaluate(table);
}

