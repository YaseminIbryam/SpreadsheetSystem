#pragma once
#include <memory>

class Node
{
public:
    virtual ~Node() = default; // заради std::unique_ptr<Node>
    virtual double evaluate() const = 0;
};

class NumberNode : public Node
{
private:
    double value;

public:
    NumberNode(double value);
    double evaluate() const final;
};


class UnaryNode : public Node 
{
private:
    char op;
    std::unique_ptr<Node> right;
public:
    UnaryNode(char op, std::unique_ptr<Node> right);
    double evaluate() const final;
};

class BinaryNode : public Node
{
private:
    char op;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

public:
    BinaryNode(char op, std::unique_ptr<Node> left,std::unique_ptr<Node> right);
    double evaluate() const final;
};