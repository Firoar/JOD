#pragma once
#include <cstddef>
#include <string>
#include "token.h"
#include <vector>

bool isAlpha(const char c);
bool isUnderScore(const char c);
bool isNumeric(const char c);
bool isAlphaNumeric(const char c);
bool isName(const char c);
bool isWord(const char c);
bool isOperator(const char c);
bool isSpace(const char c);

bool isNotAtEnd(size_t &curr, size_t &end);
void incrementPointer(size_t &p);
char getCurrentLetter(const std::string &s, size_t curr);

std::string getWord(const std::string &s, size_t &curr, size_t &end);
double getNumber(const std::string &s, size_t &curr, size_t &end);

TOKEN getOperatorTokenType(const char c);
TOKEN getNumberTokenType();

TOKEN getWordTokenType(const std::string &word);

void appendNewToken(std::vector<Token> &tokens, TOKEN tokenType, std::variant<std::string, int, double, char> tokenValue);
std::string tokenToString(TOKEN t);
std::string tokenValueToString(std::variant<std::string, int, double, char> val);