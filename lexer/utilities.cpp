#include "utilities.h"
#include "token.h"
#include <optional>
#include <vector>
#include <unordered_map>
#include <cstdlib>
#include <stdexcept>

const std::unordered_map<std::string, TOKEN> keywordsMap = {
    {"bool", TOKEN::BOOL},
    {"char", TOKEN::CHAR},
    {"true", TOKEN::TRUE},
    {"false", TOKEN::FALSE},
    {"print", TOKEN::PRINT},
    {"int64", TOKEN::INT64},
    {"string", TOKEN::STRING},
    {"double64", TOKEN::DOUBLE64},
};

bool isAlpha(const char c)
{
    if ((c >= 'a' and c <= 'z') or (c >= 'A' and c <= 'Z'))
    {
        return true;
    }
    return false;
}

bool isUnderScore(const char c)
{
    return c == '_';
}

bool isNumeric(const char c)
{
    return (c >= '0' and c <= '9');
}

bool isAlphaNumeric(const char c)
{
    return isAlpha(c) or isNumeric(c);
}

bool isName(const char c)
{
    return isUnderScore(c) or isAlpha(c);
}

bool isWord(const char c)
{
    return isUnderScore(c) or isAlphaNumeric(c);
}

bool isDot(const char c)
{
    return c == '.';
}

bool isSpace(const char c)
{
    return c == ' ' or c == '\t';
}
bool isNewLine(const char c)
{
    return c == '\n';
}
bool isSingleQuote(const char c)
{
    return c == '\'';
}
bool isDoubleQuote(const char c)
{
    return c == '\"';
}

///////////////////////////////////////////

void incrementPointer(size_t &p)
{
    ++p;
}
bool isNotAtEnd(size_t &curr, size_t &end)
{
    return curr < end;
}
char getCurrentLetter(const std::string &s, size_t curr)
{
    return s[curr];
}

std::string getWord(const std::string &s, size_t &curr, size_t &end)
{
    std::string word = "";
    while (isNotAtEnd(curr, end))
    {
        const char c = getCurrentLetter(s, curr);
        if ((isWord(c)) and (not(isSpace(c))))
        {
            word += c;
            incrementPointer(curr);
            continue;
        }
        break;
    }
    return word;
}
char getCharValue(std::string &s, size_t &curr, size_t &end)
{
    char firstSingleQuote = s[curr];
    if (curr + 2 < end and isSingleQuote(s[curr + 2]))
    {
        incrementPointer(curr);
        incrementPointer(curr);
        incrementPointer(curr);
        return s[curr - 2];
    }
    throw std::runtime_error("Single quotes can be used for only char");
}
std::string getStringValue(std::string &s, size_t &curr, size_t &end)
{
    incrementPointer(curr);
    std::string value = "";
    while (isNotAtEnd(curr, end) and not(isDoubleQuote(s[curr])))
    {
        value += s[curr];
        incrementPointer(curr);
    }
    if (not isNotAtEnd(curr, end))
    {
        throw std::runtime_error("Double quotes must be closed.");
    }
    incrementPointer(curr);
    return value;
}
std::variant<int64_t, double> getNumber(const std::string &s, size_t &curr, size_t &end)
{
    int dotCount = 0;
    std::string num1 = "", num2 = "";
    char c = ' ';

    while (isNotAtEnd(curr, end))
    {
        c = getCurrentLetter(s, curr);

        if (isNumeric(c))
        {
            if (dotCount < 1)
                num1 += c;
            else
                num2 += c;
            incrementPointer(curr);
            continue;
        }
        else if (isDot(c))
        {
            dotCount++;
            if (dotCount == 1)
            {
                num2 += '.';
                incrementPointer(curr);
                continue;
            }
            else
            {
                break;
            }
        }
        break;
    }

    if (dotCount == 0)
    {
        try
        {
            return static_cast<int64_t>(std::stoll(num1));
        }
        catch (...)
        {
            throw std::runtime_error("error while parsing string to int_64.");
        }
    }
    else if (dotCount == 1)
    {
        std::string combined = num1 + num2;
        try
        {
            return std::stod(combined);
        }
        catch (...)
        {
            throw std::runtime_error("error while parsing string to double64.");
        }
    }
    throw std::runtime_error("not a valid number : \"" + std::string(1, c) + "\"");
}

TOKEN getWordTokenType(const std::string &word)
{
    auto it = keywordsMap.find(word);
    if (it != keywordsMap.end())
        return it->second;

    return TOKEN::IDENTIFIER;
}
TOKEN getNumberTokenType()
{
    return TOKEN::NUMBER;
}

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