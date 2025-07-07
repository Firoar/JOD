#include "preetyPrint.h"
#include "../lexer/token.h"
#include "../parser/myParser.h"
#include <string>
#include <variant>
#include <list>
#include <iostream>

std::string tokenToString(TOKEN t)
{
    switch (t)
    {
    // keywords
    case TOKEN::INT64:
        return "INT64";
    case TOKEN::DOUBLE64:
        return "DOUBLE64";
    case TOKEN::BOOL:
        return "BOOL";
    case TOKEN::STRING:
        return "STRING";
    case TOKEN::CHAR:
        return "CHAR";
    case TOKEN::TRUE:
        return "TRUE";
    case TOKEN::FALSE:
        return "FALSE";
    case TOKEN::PRINT:
        return "PRINT";

    // logical / bitwise operators
    case TOKEN::AND:
        return "AND";
    case TOKEN::XOR:
        return "XOR";
    case TOKEN::OR:
        return "OR";
    case TOKEN::NOT:
        return "NOT";
    case TOKEN::EQUAL:
        return "EQUAL";
    case TOKEN::NOT_EQUAL:
        return "NOT_EQUAL";
    case TOKEN::LESS_THAN:
        return "LESS_THAN";
    case TOKEN::LESS_THAN_EQUAL:
        return "LESS_THAN_EQUAL";
    case TOKEN::GREATER_THAN:
        return "GREATER_THAN";
    case TOKEN::GREATER_THAN_EQUAL:
        return "GREATER_THAN_EQUAL";
    case TOKEN::BOR:
        return "BOR";
    case TOKEN::BAND:
        return "BAND";
    case TOKEN::BNOT:
        return "BNOT";

    // arithmetic operators
    case TOKEN::PLUS:
        return "PLUS";
    case TOKEN::MINUS:
        return "MINUS";
    case TOKEN::MULTIPLY:
        return "MULTIPLY";
    case TOKEN::DIVIDE:
        return "DIVIDE";
    case TOKEN::MODULO:
        return "MODULO";

    // punctuation
    case TOKEN::PARENTHESIS_LEFT:
        return "PARENTHESIS_LEFT";
    case TOKEN::PARENTHESIS_RIGHT:
        return "PARENTHESIS_RIGHT";
    case TOKEN::ASSIGNMENT:
        return "ASSIGNMENT";
    case TOKEN::SEMICOLON:
        return "SEMICOLON";

    // quotes
    case TOKEN::SINGLE_QUOTE:
        return "SINGLE_QUOTE";
    case TOKEN::DOUBLE_QUOTE:
        return "DOUBLE_QUOTE";

    // identifiers and literals
    case TOKEN::IDENTIFIER:
        return "IDENTIFIER";
    case TOKEN::NUMBER:
        return "NUMBER";

    case TOKEN::_EOF:
        return "_EOF";

    // fallback
    case TOKEN::UNKNOWN:
        return "UNKNOWN";
    }

    // Should never get here
    return "UNKNOWN";
}

std::string tokenValueToString(std::variant<std::string, int64_t, double, char, bool> val)
{
    return std::visit([](auto &&arg) -> std::string
                      {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::string>)
        {
            return arg;
        }
        else if constexpr (std::is_same_v<T, int64_t>)
        {
            return std::to_string(arg);
        }
        else if constexpr (std::is_same_v<T, double>)
        {
            return std::to_string(arg);
        }
        else if constexpr (std::is_same_v<T, char>)
        {
            return std::string(1, arg);
        }
        else if constexpr (std::is_same_v<T, bool>)
        {
            return std::string(1, arg);
        }
        else
        {
            return "UNKNOWN";
        } }, val);
}

void preetyPrintTokens(std::list<Token> &tokens)
{
    for (Token t : tokens)
    {
        std::cout << "Type : " << tokenToString(t.type) << " Value : " << tokenValueToString(t.value) << " line : " << t.line << std::endl;
    }
}
void preetyPrintSingleToken(Token &t)
{
    std::cout << "Type : " << tokenToString(t.type) << " Value : " << tokenValueToString(t.value) << " line : " << t.line << std::endl;
}
