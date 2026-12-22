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
        throw std::invalid_argument("unsupported operator");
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
            throw std::runtime_error("division by zero");
        return Value::number(l / r);
    case '^': 
    {
        double result = std::pow(l, r);
        if (!std::isfinite(result))
            throw std::runtime_error("invalid power");
        return Value::number(result);
    }
    default:
        throw std::invalid_argument("unsupported operator");
    }
}