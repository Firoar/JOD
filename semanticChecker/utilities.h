#pragma once
#include <string>
#include <list>
#include "../ast/ast.h"
#include <functional>

std::string errorMessageBuilder(const std::string &msg, int line);
bool expectedTypes(const ValueType &given, const std::initializer_list<ValueType> &expected);
std::string ValueTypeToText(ValueType v);
void convertExpression(Expression &e, ValueType vt);

auto Int64ToDoubl64 = [](Expression &e)
{
    convertExpression(e, ValueType::Double64);
};
auto Int64ToBool = [](Expression &e)
{
    convertExpression(e, ValueType::Int64);
};
auto Int64ToChar = [](Expression &e)
{
    convertExpression(e, ValueType::Char);
};
auto CharToString = [](Expression &e)
{
    convertExpression(e, ValueType::String);
};
auto CharToInt64 = [](Expression &e)
{
    convertExpression(e, ValueType::Int64);
};
auto CharToBool = [](Expression &e)
{
    convertExpression(e, ValueType::Bool);
};
auto CharToDouble64 = [](Expression &e)
{
    convertExpression(e, ValueType::Bool);
};
auto NoConversion = [](Expression &e)
{
    // eat five-star do nothing
};
auto BoolToDouble64 = [](Expression &e)
{
    convertExpression(e, ValueType::Double64);
};
auto BoolToInt64 = [](Expression &e)
{
    convertExpression(e, ValueType::Int64);
};
auto BoolToChar = [](Expression &e)
{
    convertExpression(e, ValueType::Char);
};
auto Double64ToBool = [](Expression &e)
{
    convertExpression(e, ValueType::Bool);
};
auto Double64ToInt64 = [](Expression &e)
{
    convertExpression(e, ValueType::Int64);
};
auto Double64ToChar = [](Expression &e)
{
    convertExpression(e, ValueType::Char);
};

struct Rule
{
    ValueType lhs;
    ValueType rhs;
    ValueType result;
    std::function<void(Expression &, Expression &)> conversionFn;
};
const std::vector<Rule> &getOperatorRules(BinaryOpeartorType op);
void checkCompatibility(ValueType varibaleType, ValueType expressionType, Expression &e);
bool isConstantExpression(const Expression &expr);