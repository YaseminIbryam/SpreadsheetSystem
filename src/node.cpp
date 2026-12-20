#include "node.h"
#include <stdexcept>
#include <utility>
#include <cmath>
NumberNode::NumberNode(double value) : value(value) {}
double NumberNode::evaluate() const
{
    return value;
}

UnaryNode::UnaryNode(char op, std::unique_ptr<Node> right) : op(op), right(std::move(right)) {}
double UnaryNode::evaluate() const {
    double r = right->evaluate();
    switch (op)
    {
    case '+':
        return r;
    case '-':
        return -r;
    default:
        throw std::invalid_argument("unsupported operator");
    }
}
BinaryNode::BinaryNode(char op, std::unique_ptr<Node> left,std::unique_ptr<Node> right) : op(op), left(std::move(left)), right(std::move(right)) {}
double BinaryNode::evaluate() const
{
    double l = left->evaluate();
    double r = right->evaluate();
    switch (op)
    {
    case '+':
        return l + r;
    case '-':
        return l - r;
    case '*':
        return l * r;
    case '/':
        if (r == 0)
            throw std::runtime_error("division by zero");
        return l / r;
    case '^': 
    {
        double result = std::pow(l, r);
        if (!std::isfinite(result))
            throw std::runtime_error("invalid power");
        return result;
    }
    default:
        throw std::invalid_argument("unsupported operator");
    }
}