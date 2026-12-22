#include "parser.h"
#include <stdexcept>
// Граматики
// expression := term  (('+' | '-') term)*
// term       := power (('*' | '/') power)*
// power      := unary ('^' unary)*
// unary      := '-' unary | primary
// primary    := NUMBER | '(' expression ')'
// Token Parser::peek() const {
//     return tokens[pos + 1];
// }
std::unique_ptr<Node> Parser::parseExpression(){
    std::unique_ptr<Node> left = parseTerm();
    while (pos < tokens.size() &&
        tokens[pos].type == TokenType::Operator &&
        (tokens[pos].text == "+" || tokens[pos].text == "-"))
    {
        char op = tokens[pos].text[0];
        ++pos;
        std::unique_ptr<Node> right = parseTerm();
        left = std::make_unique<BinaryNode>(op, std::move(left), std::move(right)); // указател към новия възел
    }
    return left;
}

std::unique_ptr<Node> Parser::parseTerm() {
    std::unique_ptr<Node> left = parsePower();
    while (pos < tokens.size() &&
        tokens[pos].type == TokenType::Operator &&
        (tokens[pos].text == "*" || tokens[pos].text == "/"))
    {
        char op = tokens[pos].text[0];
        ++pos;
        std::unique_ptr<Node> right = parsePower();
        left = std::make_unique<BinaryNode>(op, std::move(left), std::move(right)); // указател към новия възел
    }
    return left;
}

std::unique_ptr<Node> Parser::parsePower() {
    std::unique_ptr<Node> left = parseUnary();
    while (pos < tokens.size() &&
        tokens[pos].type == TokenType::Operator &&
        (tokens[pos].text == "^"))
    {
        char op = tokens[pos].text[0];
        ++pos;
        std::unique_ptr<Node> right = parseUnary();
        left = std::make_unique<BinaryNode>(op, std::move(left), std::move(right)); // указател към новия възел
    }
    return left;
}

std::unique_ptr<Node> Parser::parseUnary() {
    if (pos < tokens.size() &&
        tokens[pos].type == TokenType::Operator &&
        (tokens[pos].text == "-" || tokens[pos].text == "+"))
    {
        char op = tokens[pos].text[0];
        ++pos;
        return std::make_unique<UnaryNode>(op, parseUnary());
    }
    return parsePrimary();
}

std::unique_ptr<Node> Parser::parsePrimary() {
    if (pos < tokens.size()) {
        switch (tokens[pos].type) 
        {
            case TokenType::Number:
            {
                double value = std::stod(tokens[pos].text);
                ++pos;
                return std::make_unique<LiteralNode>(Value::number(value));
            }
            case TokenType::LeftParen:
            {
                ++pos;
                std::unique_ptr<Node> e = parseExpression();
                if (pos < tokens.size() && tokens[pos].type == TokenType::RightParen)
                {
                    ++pos;
                    return e;
                }
                else {
                    throw std::invalid_argument(") expected");
                }
            }
            default:
                throw std::invalid_argument("Unexpected token type! Token: " + tokens[pos].text + " at position " + std::to_string(pos));
        }   
    }
    throw std::invalid_argument("Unexpected end of input");
}

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens) {}

std::unique_ptr<Node> Parser::parse() {
    std::unique_ptr<Node> root = parseExpression();
    if (pos != tokens.size())
    {
        throw std::invalid_argument("Parsing couldn't finish!");
    }
    return root;
}
