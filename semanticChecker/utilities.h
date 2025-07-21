#pragma once
#include <string>
#include <list>
#include "../ast/ast.h"

std::string errorMessageBuilder(const std::string &msg, int line);
bool expectedTypes(const ValueType &given, const std::initializer_list<ValueType> &expected);
std::string ValueTypeToText(ValueType v);
void convertExpression(Expression &e, ValueType vt);