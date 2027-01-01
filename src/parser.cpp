#include "parser.h"
#include <stdexcept>

std::unique_ptr<Node> buildTree(const std::string &expression)
{
    std::vector<Token> tokens = tokenize(expression);
    Parser parser(tokens);
    std::unique_ptr<Node> root = parser.parse();
    return root;
}

// За литерали
Value tokenToValue(const Token &token) 
{
    switch (token.type)
    {
    case TokenType::Number:
        try
        {
            return Value::number(std::stod(token.text));
        }
        catch (const std::out_of_range &)
        {
            throw std::invalid_argument("The number is too large: " + token.text);
        }
    case TokenType::Bool:
        return Value::boolean(token.text == "TRUE");
    case TokenType::Date:
        return Value::date(daysFromStr(token.text));
    case TokenType::String:
        return Value::text(token.text);
    default:
        throw std::invalid_argument("Literal expected! Got: " + token.text);
    }
}
    // Граматики
    // comparison := expression (('=' | '!=' | '<' | '>') expression)*
    // expression := term  (('+' | '-') term)*
    // term       := power (('*' | '/') power)*
    // power      := unary ('^' unary)*
    // unary      := '-' unary | primary
    // primary    := NUMBER | STRING | BOOL | DATE | ADDRESS | FUNCTION '(' ... ')' | '('comparison ')'

std::unique_ptr<Node> Parser::parseComparison()
{
    std::unique_ptr<Node> left = parseExpression();
    while (pos < tokens.size() &&
           tokens[pos].type == TokenType::Operator &&
           (tokens[pos].text == "<" || tokens[pos].text == ">" ||
            tokens[pos].text == "=" || tokens[pos].text == "!="))
    {
        std::string op = tokens[pos].text;
        ++pos;
        std::unique_ptr<Node> right = parseExpression();
        left = std::make_unique<ComparisonNode>(op, std::move(left), std::move(right)); // указател към новия възел
    }
    return left;
}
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
            case TokenType::LeftParen:
            {
                ++pos;
                std::unique_ptr<Node> e = parseComparison();
                if (pos < tokens.size() && tokens[pos].type == TokenType::RightParen)
                {
                    ++pos;
                    return e;
                }
                else {
                    throw std::invalid_argument(") expected");
                }
            }
            case TokenType::Address: 
            {
                ++pos;
                return std::make_unique<ReferenceNode>(toCellAddress(tokens[pos - 1].text));
            }
            case TokenType::Function:
            {
                std::string name = tokens[pos].text;
                ++pos;
                if (pos >= tokens.size() || tokens[pos].type != TokenType::LeftParen)
                {
                    throw std::invalid_argument("( expected");
                }
                ++pos; // прескача '('
                if (name == "SUM" || name == "COUNT")
                {

                    if (pos >= tokens.size()) {
                        throw std::invalid_argument("Unexpected end of input");
                    } 
                    if (tokens[pos].type != TokenType::Address)
                    {
                        throw std::invalid_argument("Address expected! Got: " + tokens[pos].text);
                    }
                    CellAddress begin = toCellAddress(tokens[pos].text);
                    ++pos;
                    if (pos >= tokens.size())
                    {
                        throw std::invalid_argument("Unexpected end of input");
                    }
                    if (tokens[pos].type != TokenType::Semicolon)
                    {
                        throw std::invalid_argument("';' expected! Got: " + tokens[pos].text);
                    }
                    ++pos;
                    if (pos >= tokens.size())
                    {
                        throw std::invalid_argument("Unexpected end of input");
                    }
                    if (tokens[pos].type != TokenType::Address)
                    {
                        throw std::invalid_argument("Address expected! Got: " + tokens[pos].text);
                    }
                    CellAddress end = toCellAddress(tokens[pos].text);
                    ++pos;
                    if (pos >= tokens.size())
                    {
                        throw std::invalid_argument("Unexpected end of input");
                    }
                    if (tokens[pos].type != TokenType::RightParen)
                    {
                        throw std::invalid_argument("')' expected! Got: " + tokens[pos].text);
                    }
                    ++pos;
                    return std::make_unique<RangeNode>(name, begin, end);
                }
                std::vector<std::unique_ptr<Node>> args;
                if (pos < tokens.size() && tokens[pos].type != TokenType::RightParen)
                {
                    args.push_back(parseComparison());
                    while (pos < tokens.size() && tokens[pos].type == TokenType::Semicolon)
                    {
                        ++pos; // прескача ';'
                        args.push_back(parseComparison());
                    }
                }
                if(pos >= tokens.size())
                {
                    throw std::invalid_argument("Unexpected end of input");
                }
                if (tokens[pos].type != TokenType::RightParen)
                {
                    throw std::invalid_argument("')' expected! Got: " + tokens[pos].text);
                }
                ++pos; // прескача ')'
                
                return std::make_unique<FunctionNode>(name, std::move(args));
                }
            case TokenType::Number:
            case TokenType::String:
            case TokenType::Bool:
            case TokenType::Date:
            {
                ++pos;
                return std::make_unique<LiteralNode>(tokenToValue(tokens[pos - 1]));
            }
            default:
                throw std::invalid_argument("Unexpected token type! Token: " + tokens[pos].text + " at position " + std::to_string(pos));
        }   
    }
    throw std::invalid_argument("Unexpected end of input");
}

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens) {}

std::unique_ptr<Node> Parser::parse() {
    std::unique_ptr<Node> root = parseComparison();
    if (pos != tokens.size())
    {
        throw std::invalid_argument("Unexpected token '" + tokens[pos].text + "' at position " + std::to_string(pos));
    }
    return root;
}
