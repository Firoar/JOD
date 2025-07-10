#pragma once
#include <string>
#include "../lexer/token.h"
#include "../ast/ast.h"
#include <variant>
#include <list>

std::string tokenToString(TOKEN t);
std::string tokenValueToString(std::variant<std::string, int64_t, double, char, bool> val);
void preetyPrintTokens(std::list<Token> &tokens);
void preetyPrintSingleToken(Token &t);

void preetyPrintStatement(Statement &st, int spaceValue = 0);
void preetyPrintStatements(Statements &sts, int spaceValue = 0);
void preetyPrintExpression(Expression &e, int spaceValue);
