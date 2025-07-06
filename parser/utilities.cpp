#include "../lexer/token.h"
#include "utilities.h"
#include "myParser.h"
#include <vector>
#include <string>

bool isSameType(TOKEN &a, std::initializer_list<TOKEN> validTypes)
{
    for (const auto it : validTypes)
    {
        if (a == it)
            return true;
    }
    return false;
}
void isNotSemiColon(Token &a, std::string msg)
{
    if (a.type != TOKEN::SEMICOLON)
    {
        throw std::runtime_error(msg);
    }
}
bool isValidVariableType(Token &t)
{
    if (t.type == TOKEN::INT64 or t.type == TOKEN::DOUBLE64 or t.type == TOKEN::CHAR or t.type == TOKEN::STRING or t.type == TOKEN::BOOL)
    {
        return true;
    }
    return false;
}
bool isValidBuiltInFunctionType(Token &t)
{
    // as of now i only support print
    if (t.type == TOKEN::PRINT)
        return true;
    throw std::runtime_error("Expected Valid Built-In function type ast line : " + std::to_string(t.line));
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
