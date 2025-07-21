#include "utilities.h"
#include "../ast/ast.h"
#include <string>
#include <unordered_map>
#include <algorithm>
#include <list>

std::string errorMessageBuilder(const std::string &msg, int line)
{
    return "Error : " + msg + " at line : " + std::to_string(line);
}

bool expectedTypes(const ValueType &given, const std::initializer_list<ValueType> &expected)
{
    return std::find(expected.begin(), expected.end(), given) != expected.end();
}

std::string ValueTypeToText(ValueType v)
{
    switch (v)
    {
    case ValueType::Bool:
        return "bool";
    case ValueType::Char:
        return "char";
    case ValueType::Double64:
        return "double64";
    case ValueType::String:
        return "string";
    case ValueType::Int64:
        return "int64";
    default:
        return "INVALID";
    }
}

void convertExpression(Expression &e, ValueType vt)
{
    CastExpression ce;
    ce.expr = std::make_unique<Expression>();
    ce.expr->node = std::move(e.node);
    ce.expr->line = e.line;
    ce.line = e.line;
    ce.targetType = vt;

    e.node = std::move(ce);
}

void checkIfPresent(ValueType rightType, Expression &e, std::vector<ValueType> &valid, bool convertLeft = false, bool convertRight = false, ValueType ConvertLeftTo = ValueType::Int64, ValueType convertRightTo = ValueType::Int64)
{
    for (auto typePresent : valid)
    {
        if (typePresent == rightType)
        {
            if (convertLeft and convertRight)
            {
                convertExpression(e, ConvertLeftTo);
                convertExpression(e, convertRightTo);
            }
            else if (convertLeft)
            {
                convertExpression(e, ConvertLeftTo);
            }
            else if (convertRight)
            {
                convertExpression(e, convertRightTo);
            }
            return;
        }
    }
    throw std::runtime_error(".....");
}

ValueType checkAndConvert(ValueType leftType, ValueType rightType, BinaryOpeartorType bo, Expression &e, std::unordered_map<ValueType, std::vector<ValueType>> &valids)
{
    if (expectedTypes(leftType, {ValueType::Int64}))
    {
        switch (rightType)
        {
        case ValueType::Int64:
            return ValueType::Int64;
        case ValueType::Double64:

            break;
        case ValueType::Char:
            break;
        case ValueType::Bool:
            break;
        case ValueType::String:
            break;

        default:
            break;
        }
    }
    else if (expectedTypes(leftType, {ValueType::Double64}))
    {
        switch (rightType)
        {
        case ValueType::Int64:
            break;
        case ValueType::Double64:
            break;
        case ValueType::Char:
            break;
        case ValueType::Bool:
            break;
        case ValueType::String:
            break;

        default:
            break;
        }
    }
    else if (expectedTypes(leftType, {ValueType::Char}))
    {
        switch (rightType)
        {
        case ValueType::Int64:
            break;
        case ValueType::Double64:
            break;
        case ValueType::Char:
            break;
        case ValueType::Bool:
            break;
        case ValueType::String:
            break;

        default:
            break;
        }
    }
    else if (expectedTypes(leftType, {ValueType::Bool}))
    {
    }
    else if (expectedTypes(leftType, {ValueType::String}))
    {
    }
}