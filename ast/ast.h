#pragma once
#include <variant>
#include <string>
#include <memory>
#include <vector>

//////////////////////
// expressions
struct Int64Literal
{
    int64_t value;
};
struct Double64Literal
{
    double value;
};
struct BoolLiteral
{
    bool value;
};
struct CharLiteral
{
    char value;
};
struct StringLiteral
{
    std::string value;
};
struct Identifier
{
    std::string value;
};

//////////////////
struct Expression;

struct BinaryExpr
{
    std::string op;
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
};

struct UnaryExpr
{
    std::string op;
    std::unique_ptr<Expression> expr;
};

//////////////////
// all expressions
struct Expression
{
    std::variant<
        Int64Literal,
        Double64Literal,
        BoolLiteral,
        CharLiteral,
        StringLiteral,
        Identifier,
        UnaryExpr,
        BinaryExpr>
        node;
};

///////////////////
// statements
struct Assignment
{
    Identifier left;
    Expression right;
};

struct PrintStmt
{
    Expression expr;
};

struct Statement
{
    std::variant<Assignment, PrintStmt> node;
};

struct Statements
{
    std::vector<Statement> list;
};
