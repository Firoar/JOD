#pragma once
#include "../lexer/token.h"
#include "../ast/ast.h"
#include "../ast/ast.h"
#include <string>

bool isSameType(TOKEN &a, std::initializer_list<TOKEN> validTypes);
bool isValidVariableType(Token &a);
bool isValidIdentifierType(Token &a);
bool isValidBuiltInFunctionType(Token &t);
void isNotSemiColon(Token &a, std::string msg);

ValueType getValueType(Token &a);