#include "node.h"
#include "table.h"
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
FunctionNode::FunctionNode(const std::string &name, std::vector<std::unique_ptr<Node>> args) : name(name), args(std::move(args)) {}
Value FunctionNode::evaluate(const Table &table) const {
    std::size_t size = args.size();
    if (name == "IF")
    {
        if(size != 3) {
            throw std::invalid_argument(name + " requires 3 arguments, got: " + std::to_string(size));
        }
        if(args[0]->evaluate(table).toBool()) {
            return args[1]->evaluate(table);
        }
        else {
            return args[2]->evaluate(table);
        }

    }
    else if (name == "NOT")
    {
        if (size != 1)
        {
            throw std::invalid_argument(name + " requires 1 argument, got: " + std::to_string(size));
        }
        return Value::boolean(!(args[0]->evaluate(table).toBool()));

    }
    else if (name == "CONCATENATE")
    {
        if (size != 2)
        {
            throw std::invalid_argument(name + " requires 2 arguments, got: " + std::to_string(size));
        }
        return Value::text(args[0]->evaluate(table).toString() + args[1]->evaluate(table).toString());
    }
    else if (name == "AND")
    {
        if (size < 1)
        {
            throw std::invalid_argument(name + " requires 1 or more arguments, got: " + std::to_string(size));
        }
        bool res = true;
        for (const auto& arg : args)
        {
            res = arg->evaluate(table).toBool() && res;
        }
        return Value::boolean(res);
    }
    else if (name == "OR")
    {
        if (size < 1)
        {
            throw std::invalid_argument(name + " requires 1 or more arguments, got: " + std::to_string(size));
        }
        bool res = false;
        for (const auto &arg : args)
        {
            res = arg->evaluate(table).toBool() || res;
        }
        return Value::boolean(res);
    }
    throw std::invalid_argument("Unknown function: " + name);
}


ReferenceNode::ReferenceNode(const CellAddress& address) : address(address) {}

Value ReferenceNode::evaluate(const Table &table) const{
    return table.get(address);
}


RangeNode::RangeNode(const std::string &name, const CellAddress &begin, const CellAddress &end) : name(name), begin(begin), end(end) {}
Value RangeNode::evaluate(const Table &table) const {
    std::vector<CellAddress> addresses = table.addressesIn(begin, end);
    if(name == "SUM") {
        double sum = 0;
        for(const CellAddress& a: addresses) {
            sum += table.get(a).toNumber();
        }
        return Value::number(sum);
    }
    else if (name == "COUNT") {
        return Value::number(static_cast<double>(addresses.size()));
    }
    else {
        throw std::logic_error(""); //to do
    }
}