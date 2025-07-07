#pragma once
#include <string>
#include "../lexer/token.h"
#include <variant>
#include <list>

std::string tokenToString(TOKEN t);
std::string tokenValueToString(std::variant<std::string, int64_t, double, char, bool> val);
void preetyPrintTokens(std::list<Token> &tokens);
void preetyPrintSingleToken(Token &t);
