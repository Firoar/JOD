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

static const std::vector<Rule> ArithmeticRules = {
    {ValueType::Double64, ValueType::Double64, ValueType::Double64, [](Expression &l, Expression &r)
     { NoConversion(l); }},

    {ValueType::Int64, ValueType::Double64, ValueType::Double64, [](Expression &l, Expression &r)
     { Int64ToDoubl64(l); }},
    {ValueType::Double64, ValueType::Int64, ValueType::Double64, [](Expression &l, Expression &r)
     { Int64ToDoubl64(r); }},

    {ValueType::Double64, ValueType::Char, ValueType::Double64,
     [](Expression &l, Expression &r)
     { CharToDouble64(r); }},
    {ValueType::Char, ValueType::Double64, ValueType::Double64,
     [](Expression &l, Expression &r)
     { CharToDouble64(l); }},

    {ValueType::Double64, ValueType::Bool, ValueType::Double64,
     [](Expression &l, Expression &r)
     { Int64ToDoubl64(r); }},
    {ValueType::Bool, ValueType::Double64, ValueType::Double64,
     [](Expression &l, Expression &r)
     { Int64ToDoubl64(l); }},

    {ValueType::Int64, ValueType::Int64, ValueType::Int64, [](Expression &l, Expression &r)
     { NoConversion(l); }},
    {ValueType::Int64, ValueType::Char, ValueType::Int64,
     [](Expression &l, Expression &r)
     { CharToInt64(r); }},
    {ValueType::Char, ValueType::Int64, ValueType::Int64,
     [](Expression &l, Expression &r)
     { CharToInt64(l); }},
    {ValueType::Int64, ValueType::Bool, ValueType::Int64,
     [](Expression &l, Expression &r)
     { BoolToInt64(r); }},
    {ValueType::Bool, ValueType::Int64, ValueType::Int64,
     [](Expression &l, Expression &r)
     { BoolToInt64(l); }},
    {ValueType::Char, ValueType::Char, ValueType::Int64,
     [](Expression &l, Expression &r)
     { CharToInt64(r);CharToInt64(l); }},
    {ValueType::Char, ValueType::Bool, ValueType::Int64,
     [](Expression &l, Expression &r)
     { CharToInt64(l); BoolToInt64(r); }},
    {ValueType::Bool, ValueType::Char, ValueType::Int64,
     [](Expression &l, Expression &r)
     {CharToInt64(r); BoolToInt64(l); }},
    {ValueType::Bool, ValueType::Bool, ValueType::Int64,
     [](Expression &l, Expression &r)
     { BoolToInt64(l); BoolToInt64(r); }},

};

static const std::vector<Rule> ConcatRules = {
    {ValueType::String, ValueType::String, ValueType::String, [](Expression &l, Expression &r)
     { NoConversion(r); }},
    {ValueType::String, ValueType::Char, ValueType::String,
     [](Expression &l, Expression &r)
     { CharToString(r); }},
    {ValueType::Char, ValueType::String, ValueType::String,
     [](Expression &l, Expression &r)
     { CharToString(l); }},
};

static const std::vector<Rule> LogicalRules = {
    /* Any mix of numeric‐like operands                                    */
    {ValueType::Int64, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Int64ToBool(r);Int64ToBool(l); }},
    {ValueType::Int64, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Int64ToBool(l); Double64ToBool(r); }},
    {ValueType::Double64, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Int64ToBool(r); Double64ToBool(l); }},
    {ValueType::Double64, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Double64ToBool(l);Double64ToBool(r); }},
    {ValueType::Char, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToBool(l);CharToBool(r); }},
    {ValueType::Char, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToBool(l); Int64ToBool(r); }},
    {ValueType::Int64, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToBool(r); Int64ToBool(l); }},
    {ValueType::Char, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToBool(l); Double64ToBool(r); }},
    {ValueType::Double64, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToBool(r); Double64ToBool(l); }},
    {ValueType::Bool, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { NoConversion(l); }},
    {ValueType::Bool, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Int64ToBool(r); }},
    {ValueType::Int64, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Int64ToBool(l); }},
    {ValueType::Bool, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Double64ToBool(r); }},
    {ValueType::Double64, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Double64ToBool(l); }},
    {ValueType::Bool, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToBool(r); }},
    {ValueType::Char, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToBool(l); }},
};

static const std::vector<Rule> RelationalRules = {
    {ValueType::Double64, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { NoConversion(l); }},
    {ValueType::Double64, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Int64ToDoubl64(r); }},
    {ValueType::Int64, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { Int64ToDoubl64(l); }},
    {ValueType::Double64, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToDouble64(r); }},
    {ValueType::Char, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToDouble64(l); }},
    {ValueType::Double64, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { BoolToDouble64(r); }},
    {ValueType::Bool, ValueType::Double64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { BoolToDouble64(l); }},

    {ValueType::Int64, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { NoConversion(l); }},
    {ValueType::Int64, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToInt64(r); }},
    {ValueType::Char, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToInt64(l); }},
    {ValueType::Char, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { CharToInt64(l); CharToInt64(r); }},
    {ValueType::Int64, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { BoolToInt64(r); }},
    {ValueType::Bool, ValueType::Int64, ValueType::Bool,
     [](Expression &l, Expression &r)
     { BoolToInt64(l); }},
    {ValueType::Bool, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { BoolToInt64(l); BoolToInt64(r); }},
    {ValueType::Char, ValueType::Bool, ValueType::Bool,
     [](Expression &l, Expression &r)
     { BoolToInt64(r); CharToInt64(l); }},
    {ValueType::Bool, ValueType::Char, ValueType::Bool,
     [](Expression &l, Expression &r)
     { BoolToInt64(l); CharToInt64(r); }},
};

static const std::vector<Rule> BitwiseRules = {
    {ValueType::Int64, ValueType::Int64, ValueType::Int64,
     [](Expression &l, Expression &r)
     { NoConversion(l); }},
    {ValueType::Int64, ValueType::Char, ValueType::Int64,
     [](Expression &l, Expression &r)
     { CharToInt64(r); }},
    {ValueType::Char, ValueType::Int64, ValueType::Int64,
     [](Expression &l, Expression &r)
     { CharToInt64(l); }},
    {ValueType::Char, ValueType::Char, ValueType::Int64,
     [](Expression &l, Expression &r)
     { CharToInt64(l);CharToInt64(r); }},
    {ValueType::Int64, ValueType::Bool, ValueType::Int64,
     [](Expression &l, Expression &r)
     { BoolToInt64(r); }},
    {ValueType::Bool, ValueType::Int64, ValueType::Int64,
     [](Expression &l, Expression &r)
     { BoolToInt64(l); }},
    {ValueType::Char, ValueType::Bool, ValueType::Int64,
     [](Expression &l, Expression &r)
     {CharToInt64(l);BoolToInt64(r); }},
    {ValueType::Bool, ValueType::Char, ValueType::Int64,
     [](Expression &l, Expression &r)
     {BoolToInt64(l);CharToInt64(r); }},
    {ValueType::Bool, ValueType::Bool, ValueType::Int64,
     [](Expression &l, Expression &r)
     {BoolToInt64(l);BoolToInt64(r); }},
};

static const std::vector<Rule> PlusRules = []
{
    std::vector<Rule> v;
    v.insert(v.end(), ArithmeticRules.begin(), ArithmeticRules.end());
    v.insert(v.end(), ConcatRules.begin(), ConcatRules.end());
    return v;
}();

static const std::unordered_map<BinaryOpeartorType, std::vector<Rule>> operatorRules = {
    {BinaryOpeartorType::PLUS, PlusRules},
    {BinaryOpeartorType::MINUS, ArithmeticRules},
    {BinaryOpeartorType::MULTIPLY, ArithmeticRules},
    {BinaryOpeartorType::DIVIDE, ArithmeticRules},
    {BinaryOpeartorType::MODULO, ArithmeticRules},
    {BinaryOpeartorType::AND, LogicalRules},
    {BinaryOpeartorType::OR, LogicalRules},
    {BinaryOpeartorType::BAND, BitwiseRules},
    {BinaryOpeartorType::BOR, BitwiseRules},
    {BinaryOpeartorType::XOR, BitwiseRules},
    {BinaryOpeartorType::LESS_THAN, RelationalRules},
    {BinaryOpeartorType::LESS_THAN_EQUAL, RelationalRules},
    {BinaryOpeartorType::GREATER_THAN, RelationalRules},
    {BinaryOpeartorType::GREATER_THAN_EQUAL, RelationalRules},
    {BinaryOpeartorType::EQUAL, RelationalRules},
    {BinaryOpeartorType::NOT_EQUAL, RelationalRules},
};

const std::vector<Rule> &getOperatorRules(BinaryOpeartorType op)
{
    auto it = operatorRules.find(op);
    if (it != operatorRules.end())
    {
        return it->second;
    }
    throw std::runtime_error("Unsupported operator");
}
