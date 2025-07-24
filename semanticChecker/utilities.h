#pragma once
#include <string>
#include <list>
#include "../ast/ast.h"
#include <functional>

std::string errorMessageBuilder(const std::string &msg, int line);
bool expectedTypes(const ValueType &given, const std::initializer_list<ValueType> &expected);
std::string ValueTypeToText(ValueType v);
void convertExpression(Expression &e, ValueType vt);

inline auto Int64ToDoubl64 = [](Expression &e)
{
    convertExpression(e, ValueType::Double64);
};
inline auto Int64ToBool = [](Expression &e)
{
    convertExpression(e, ValueType::Bool);
};
inline auto Int64ToChar = [](Expression &e)
{
    convertExpression(e, ValueType::Char);
};
inline auto CharToString = [](Expression &e)
{
    convertExpression(e, ValueType::String);
};
inline auto CharToInt64 = [](Expression &e)
{
    convertExpression(e, ValueType::Int64);
};
inline auto CharToBool = [](Expression &e)
{
    convertExpression(e, ValueType::Bool);
};
inline auto CharToDouble64 = [](Expression &e)
{
    convertExpression(e, ValueType::Double64);
};
inline auto NoConversion = [](Expression &e)
{
    // eat five-star do nothing
};
inline auto BoolToDouble64 = [](Expression &e)
{
    convertExpression(e, ValueType::Double64);
};
inline auto BoolToInt64 = [](Expression &e)
{
    convertExpression(e, ValueType::Int64);
};
inline auto BoolToChar = [](Expression &e)
{
    convertExpression(e, ValueType::Char);
};
inline auto Double64ToBool = [](Expression &e)
{
    convertExpression(e, ValueType::Bool);
};
inline auto Double64ToInt64 = [](Expression &e)
{
    convertExpression(e, ValueType::Int64);
};
inline auto Double64ToChar = [](Expression &e)
{
    convertExpression(e, ValueType::Char);
};
inline auto StringToBool = [](Expression &e)
{
    convertExpression(e, ValueType::Bool);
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
void wrapConditionalExpression(ValueType expressionType, Expression &e);