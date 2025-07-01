#include "utilities.h"
#include "token.h"
#include <optional>
#include <vector>
#include <unordered_map>
#include <cstdlib>

const std::vector<char> operators = {'+', '=', '(', ')', ';'};
const std::unordered_map<std::string, TOKEN> keywordsMap = {
    {"var", TOKEN::VAR}, {"print", TOKEN::PRINT}};

const std::unordered_map<char, TOKEN> operatorsMap = {
    {'+', TOKEN::PLUS},
    {'=', TOKEN::ASSIGNMENT},
    {'(', TOKEN::PARENTHESIS_LEFT},
    {')', TOKEN::PARENTHESIS_RIGHT},
    {';', TOKEN::SEMICOLON}};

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

bool isOperator(const char c)
{
    for (const char op : operators)
    {
        if (op == c)
            return true;
    }
    return false;
}
bool isDot(const char c)
{
    return c == '.';
}

bool isSpace(const char c)
{
    return c == ' ' or c == '\t';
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
double getNumber(const std::string &s, size_t &curr, size_t &end)
{

    std::string num = "";
    while (isNotAtEnd(curr, end))
    {
        const char c = getCurrentLetter(s, curr);
        if (isNumeric(c) or isDot(c))
        {
            num += c;
            incrementPointer(curr);
            continue;
        }
        break;
    }
    double number = std::stod(num);
    return number;
}
TOKEN getOperatorTokenType(const char c)
{
    auto it = operatorsMap.find(c);
    if (it != operatorsMap.end())
        return it->second;
    return TOKEN::PLUS;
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

void appendNewToken(std::vector<Token> &tokens, TOKEN tokenType, std::variant<std::string, int, double, char> tokenValue)
{
    Token t = Token(tokenType, tokenValue);
    tokens.push_back(t);
}
std::string tokenToString(TOKEN t)
{
    switch (t)
    {
    case TOKEN::VAR:
        return "VAR";
    case TOKEN::PRINT:
        return "PRINT";
    case TOKEN::PLUS:
        return "PLUS";
    case TOKEN::PARENTHESIS_LEFT:
        return "PARENTHESIS_LEFT";
    case TOKEN::PARENTHESIS_RIGHT:
        return "PARENTHESIS_RIGHT";
    case TOKEN::ASSIGNMENT:
        return "ASSIGNMENT";
    case TOKEN::SEMICOLON:
        return "SEMICOLON";
    case TOKEN::IDENTIFIER:
        return "IDENTIFIER";
    case TOKEN::NUMBER:
        return "NUMBER";
    default:
        return "UNKNOWN";
    }
}
std::string tokenValueToString(std::variant<std::string, int, double, char> val)
{
    return std::visit([](auto &&arg) -> std::string
                      {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::string>)
        {
            return arg;
        }
        else if constexpr (std::is_same_v<T, int>)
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
        else
        {
            return "UNKNOWN";
        } }, val);
}