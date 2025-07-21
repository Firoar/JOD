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
    Bool,
};
enum class UnaryOperatorType
{
    NOT,
    BNOT,
    PLUS,
    MINUS,
};
enum class BinaryOpeartorType
{
    PLUS,
    MINUS,
    AND,
    OR,
    BAND,
    BOR,
    XOR,
    MULTIPLY,
    DIVIDE,
    MODULO,
    LESS_THAN,
    LESS_THAN_EQUAL,
    GREATER_THAN,
    GREATER_THAN_EQUAL,
    EQUAL,
    NOT_EQUAL,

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
    BinaryOpeartorType op;
    std::unique_ptr<Expression> left;
    std::unique_ptr<Expression> right;
};

struct UnaryExpression
{
    UnaryOperatorType op;
    std::unique_ptr<Expression> expr;
};
struct CastExpression
{
    std::unique_ptr<Expression> expr;
    ValueType targetType;
    int line;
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
        BinaryExpression,
        CastExpression>
        node;
    int line;
};

///////////////////
// statements
struct Assignment
{
    Identifier left;
    std::unique_ptr<Expression> right;
    int line;
};

struct VariableDeclaration
{
    ValueType typeName;
    Identifier name;
    std::unique_ptr<Expression> initializer;
    int line;
};

struct PrintStatement
{
    std::unique_ptr<Expression> expression;
    int line;
};

struct Statement;
struct Statements
{
    std::vector<Statement> statements;
};

struct ConditionalStatements
{
    struct IfScope
    {
        std::unique_ptr<Expression> expression;
        Statements body;
        int line;

        IfScope() = default;
        IfScope(IfScope &&) = default;
        IfScope &operator=(IfScope &&) = default;

        IfScope(const IfScope &) = delete;
        IfScope &operator=(const IfScope &) = delete;
    };
    struct ElifScope
    {
        std::unique_ptr<Expression> expression;
        Statements body;
        int line;

        ElifScope() = default;
        ElifScope(ElifScope &&) = default;
        ElifScope &operator=(ElifScope &&) = default;

        ElifScope(const ElifScope &) = delete;
        ElifScope &operator=(const ElifScope &) = delete;
    };
    struct ElseScope
    {
        Statements body;
        int line;

        ElseScope() = default;
        ElseScope(ElseScope &&) = default;
        ElseScope &operator=(ElseScope &&) = default;

        ElseScope(const ElseScope &) = delete;
        ElseScope &operator=(const ElseScope &) = delete;
    };
    IfScope ifScope;
    std::vector<ElifScope> elifScope;
    std::vector<ElseScope> elseScope;
};
struct Statement
{
    std::variant<Assignment, PrintStatement, VariableDeclaration, ConditionalStatements> node;

    Statement() = default;

    // Allow move
    Statement(Statement &&) = default;
    Statement &operator=(Statement &&) = default;

    // Forbid copy
    Statement(const Statement &) = delete;
    Statement &operator=(const Statement &) = delete;
};
