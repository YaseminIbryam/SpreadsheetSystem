#pragma once
#include <memory>
#include "value.h"
#include "table.h"
#include "address.h"

class Node
{
public:
    virtual ~Node() = default; // заради std::unique_ptr<Node>
    virtual Value evaluate(const Table &table) const = 0;
};

class LiteralNode : public Node
{
private:
    Value value;

public:
    LiteralNode(Value value);
    Value evaluate(const Table& ) const final;
};


class UnaryNode : public Node 
{
private:
    char op;
    std::unique_ptr<Node> right;
public:
    UnaryNode(char op, std::unique_ptr<Node> right);
    Value evaluate(const Table &table) const final;
};

class BinaryNode : public Node
{
private:
    char op;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

public:
    BinaryNode(char op, std::unique_ptr<Node> left,std::unique_ptr<Node> right);
    Value evaluate(const Table &table) const final;
};

class ComparisonNode : public Node
{
private:
    std::string op;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
public:
    ComparisonNode(const std::string& op, std::unique_ptr<Node> left, std::unique_ptr<Node> right);

    Value evaluate(const Table &table) const final;
};

class FunctionNode :public Node
{
private:

public:
};

// class ReferenceNode : public Node 
// {
// private:
//     CellAddress address;
// public:
//     ReferenceNode(const CellAddress&);
//     Value evaluate(const Table &table) const final;
// }