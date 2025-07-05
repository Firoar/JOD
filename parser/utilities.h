#pragma once
#include "../lexer/token.h"
#include "../ast/ast.h"
#include "../ast/ast.h"

template <typename... Args>
bool isSameType(TOKEN a, Args... args);
bool isValidVariableType(Token &a);
bool isValidIdentifierType(Token &a);
bool isNotSemiColon(Token &a);
ValueType getValueType(Token &a);