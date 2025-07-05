#include "../lexer/token.h"
#include "utilities.h"
#include <vector>
#include <string>

template <typename... Args>
bool isSameType(TOKEN a, Args... args)
{
    std::vector<TOKEN> vec{args...};
    for (auto it : vec)
        if (it == a)
            return true;
    return false;
}
bool isNotSemiColon(Token &a)
{
    return a.type != TOKEN::SEMICOLON;
}
bool isValidVariableType(Token &t)
{
    if (t.type == TOKEN::INT64 or t.type == TOKEN::DOUBLE64 or t.type == TOKEN::CHAR or t.type == TOKEN::STRING or t.type == TOKEN::BOOL)
    {
        return true;
    }
    throw std::runtime_error("Expected Valid VariableType at line : " + std::to_string(t.line));
}
ValueType getValueType(Token &t)
{
    ValueType vt;

    if (t.type == TOKEN::INT64)
    {
        vt = ValueType::Int64;
    }
    else if (t.type == TOKEN::DOUBLE64)
    {
        vt = ValueType::Double64;
    }
    else if (t.type == TOKEN::STRING)
    {
        vt = ValueType::String;
    }
    else if (t.type == TOKEN::CHAR)
    {
        vt = ValueType::Char;
    }
    else if (t.type == TOKEN::BOOL)
    {
        vt = ValueType::Bool;
    }
    return vt;
}
bool isValidIdentifierType(Token &t)
{
    if (t.type == TOKEN::IDENTIFIER)
    {
        return true;
    }
    throw std::runtime_error("Expected identifier at line : " + std::to_string(t.line));
}