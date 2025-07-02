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
    PRINT,

    // operators
    PLUS,
    PARENTHESIS_LEFT,
    PARENTHESIS_RIGHT,
    ASSIGNMENT,
    SEMICOLON,
    SINGLE_QUOTE,
    DOUBLE_QUOTE,

    //
    IDENTIFIER,
    NUMBER

};

struct Token
{
    TOKEN type;
    std::variant<std::string, int64_t, double, char> value;
    int line;

    Token(TOKEN t, std::variant<std::string, int64_t, double, char> val, int l)
    {
        type = t;
        value = val;
        line = l;
    }
};
