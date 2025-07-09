#pragma once
#include <vector>
#include <string>
#include <variant>

enum class TOKEN
{
    // keywords
    INT64,
    DOUBLE64,
    BOOL,
    STRING,
    CHAR,
    TRUE,
    FALSE,
    PRINT,
    IF,
    ELIF,
    ELSE,

    AND,
    XOR,
    OR,
    NOT,
    EQUAL,
    NOT_EQUAL,
    LESS_THAN,
    LESS_THAN_EQUAL,
    GREATER_THAN,
    GREATER_THAN_EQUAL,
    BOR,
    BAND,
    BNOT,

    // operators
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    MODULO,

    PARENTHESIS_LEFT,
    PARENTHESIS_RIGHT,
    CURLY_LEFT,
    CURLY_RIGHT,
    ASSIGNMENT,
    SEMICOLON,

    SINGLE_QUOTE,
    DOUBLE_QUOTE,

    //
    IDENTIFIER,
    NUMBER,

    _EOF,
    UNKNOWN,
};

struct Token
{
    TOKEN type;
    std::variant<std::string, int64_t, double, char, bool> value;
    int line;

    Token(TOKEN t, std::variant<std::string, int64_t, double, char, bool> val, int l)
    {
        type = t;
        value = val;
        line = l;
    }
};
