#include "node.h"
#include <stdexcept>
#include <utility>
#include <cmath>
LiteralNode::LiteralNode(Value value) : value(value) {}
Value LiteralNode::evaluate(const Table& ) const
{
    return value;
}

UnaryNode::UnaryNode(char op, std::unique_ptr<Node> right) : op(op), right(std::move(right)) {}
Value UnaryNode::evaluate(const Table &table) const
{
    double r = right->evaluate(table).toNumber();
    switch (op)
    {
    case '+':
        return Value::number(r);
    case '-':
        return Value::number(-r);
    default:
        throw std::invalid_argument(std::string("Unsupported operator: ") + op);
    }
}
BinaryNode::BinaryNode(char op, std::unique_ptr<Node> left,std::unique_ptr<Node> right) : op(op), left(std::move(left)), right(std::move(right)) {}
Value BinaryNode::evaluate(const Table &table) const
{
    double l = left->evaluate(table).toNumber();
    double r = right->evaluate(table).toNumber();
    switch (op)
    {
    case '+':
        return Value::number(l + r);
    case '-':
        return Value::number(l - r);
    case '*':
        return Value::number(l * r);
    case '/':
        if (r == 0)
            throw std::runtime_error("Division by zero");
        return Value::number(l / r);
    case '^': 
    {
        if (l < 0 && std::isfinite(r) && std::trunc(r) != r)
            throw std::runtime_error("Negative base with non-integer exponent is not supported");

        double result = std::pow(l, r);
        if (!std::isfinite(result))
            throw std::runtime_error("This power operation is undefined or out of range.");
    }
    default:
        throw std::invalid_argument(std::string("Unsupported operator: ") + op);
    }
}