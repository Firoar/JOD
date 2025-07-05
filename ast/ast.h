#pragma once
#include <variant>
#include <string>
#include <variant>
#include "../lexer/token.h"
#include <memory>
#include <vector>

//////////////////////
// valueType
enum class ValueType
{
    Int64,
    Double64,
    String,
    Char,
    Bool
};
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

struct BinaryExpression
{
    std::string op;
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
};

struct UnaryExpression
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
        UnaryExpression,
        BinaryExpression>
        node;
};

///////////////////
// statements
struct Assignment
{
    Identifier left;
    Expression right;
};

struct VariableDeclaration
{
    ValueType typeName;
    Identifier name;
    std::unique_ptr<Expression> initializer;
};

struct PrintStmt
{
    Expression expr;
};

struct Statement
{
    std::variant<Assignment, PrintStmt, VariableDeclaration> node;
};

struct Statements
{
    std::vector<Statement> statements;
};
