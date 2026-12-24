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
        throw std::logic_error(std::string("Unexpected operator: ") + op);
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
        return Value::number(result);
    }
    default:
        throw std::logic_error(std::string("Unexpected operator: ") + op);
    }
}

ComparisonNode::ComparisonNode(const std::string& op, std::unique_ptr<Node> left, std::unique_ptr<Node> right) : op(op), left(std::move(left)), right(std::move(right)) {}

Value ComparisonNode::evaluate(const Table &table) const {
    Value l = left->evaluate(table);
    Value r = right->evaluate(table);
    int result = l.compare(r);
    if(op == "<") {
        return Value::boolean(result < 0);
    }
    else if(op == ">") {
        return Value::boolean(result > 0);
    }
    else if(op == "=") {
        return Value::boolean(result == 0);
    }
    else if(op == "!=") {
        return Value::boolean(result != 0);
    }
    else {
        throw std::logic_error(std::string("Unexpected operator: ") + op);
    }
}

// ReferenceNode::ReferenceNode(const CellAddress& address) : address(address) {}

// // Value ReferenceNode::evaluate(const Table &table) {
    
// // }
