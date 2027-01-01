#include "table.h"
#include <algorithm>
#include <cctype>
#include "tokenizer.h"
#include "parser.h"
#include "value.h"
#include <stdexcept>
#include "textHelpers.h"
namespace
{

    std::unique_ptr<Node> literalTree(const std::string &text)
    {
        std::vector<Token> tokens = tokenize(text);

        if (tokens.size() == 1)
        {

            const Token &tok = tokens[0];
            if (tok.type == TokenType::Number ||
                tok.type == TokenType::String ||
                tok.type == TokenType::Bool ||
                tok.type == TokenType::Date)
            {
                return std::make_unique<LiteralNode>(tokenToValue(tok));
            }
        }
        if (tokens.size() == 2 &&
            tokens[0].type == TokenType::Operator &&
            (tokens[0].text == "-" || tokens[0].text == "+") &&
            tokens[1].type == TokenType::Number)
        {
            Value val = tokenToValue(tokens[1]);
            if (tokens[0].text == "-") {
                return std::make_unique<LiteralNode>(Value::number(-val.toNumber()));
            }
            else {
                return std::make_unique<LiteralNode>(Value::number(val.toNumber()));
            }
                
        }

        throw std::invalid_argument(
            "Not a number, a quoted text, TRUE/FALSE or a date: " + text);
    }
    class EvaluationGuard
    {
    private:
        std::set<CellAddress> &inside;
        CellAddress address;

    public:
        EvaluationGuard(std::set<CellAddress> &inside, const CellAddress &address)
            : inside(inside), address(address)
        {
            if (!inside.insert(address).second)
                throw std::runtime_error("cyclic reference");
        }
        ~EvaluationGuard() { inside.erase(address); }
    };
} 


Value Table::get(const CellAddress &address) const {
    auto it = cells.find(address);
    if (it == cells.end() || !it->second.tree)
    {
        return Value();
    }
    EvaluationGuard guard(evaluating, address);
    return it->second.tree->evaluate(*this);
}

std::size_t Table::size() const {
    return cells.size();
}

std::vector<CellAddress> Table::addressesIn(const CellAddress &begin, const CellAddress &end) const
{
    const unsigned long long top = std::min(begin.row, end.row);
    const unsigned long long bottom = std::max(begin.row, end.row);
    const unsigned long long left = std::min(begin.col, end.col);
    const unsigned long long right = std::max(begin.col, end.col);
    std::vector<CellAddress> nonEmpty = {};
    for (auto it = cells.lower_bound(CellAddress{top, left}); it != cells.end() && it->first.row <= bottom; ++it)
    {
        if(left <= it->first.col && it->first.col <= right) {
            nonEmpty.push_back(it->first);
        }
    }
    return nonEmpty;
}

void Table::set(const CellAddress &address, const std::string &expression)
{
    std::string_view trimmed = trimView(expression);
    if (trimmed.empty())
    {
        cells.erase(address);
        return;
    }
    
    std::string newExpr(trimmed);
    std::unique_ptr<Node> root;
    if (trimmed.front() == '=')
    {
        root = buildTree(newExpr.substr(1));
    }
    else
    {
        root = literalTree(newExpr);
    }

    cells[address] = Cell{newExpr, std::move(root)}; 
}

std::string Table::textOf(const CellAddress &address) const {

    auto it = cells.find(address);
    if (it == cells.end())
    {
        return "";
    }
    return it->second.text;
}

std::vector<CellAddress> Table::addresses() const {
    std::vector<CellAddress> addresses = {};
    for(auto it = cells.begin(); it != cells.end(); ++it) {
        addresses.push_back(it->first);
    }
    return addresses;
}