#pragma once
#include <vector>
#include <string>
#include <variant>

enum class TOKEN
{
    // keywords
    VAR,
    PRINT,

    // operators
    PLUS,
    PARENTHESIS_LEFT,
    PARENTHESIS_RIGHT,
    ASSIGNMENT,
    SEMICOLON,

    //
    IDENTIFIER,
    NUMBER

};

struct Token
{
    TOKEN type;
    std::variant<std::string, int, double, char> value;

    Token(TOKEN t, std::variant<std::string, int, double, char> val)
    {
        type = t;
        value = val;
    }
};
