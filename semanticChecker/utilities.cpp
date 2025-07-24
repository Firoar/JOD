#include "utilities.h"
#include "../ast/ast.h"
#include <string>
#include <unordered_map>
#include <algorithm>
#include <list>
#include <stdexcept>

std::unordered_map<ValueType, std::vector<ValueType>> compatibleWith = {
    {ValueType::Int64, {ValueType::Bool, ValueType::Char, ValueType::Double64, ValueType::Int64}},
    {ValueType::Bool, {ValueType::Bool, ValueType::Char, ValueType::Double64, ValueType::Int64}},
    {ValueType::Char, {ValueType::Bool, ValueType::Char, ValueType::Double64, ValueType::Int64}},
    {ValueType::Double64, {ValueType::Bool, ValueType::Char, ValueType::Double64, ValueType::Int64}},
    {ValueType::String, {ValueType::String}}};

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

static const std::vector<Rule> PlusRules = []
{
    std::vector<Rule> v;
    v.insert(v.end(), ArithmeticRules.begin(), ArithmeticRules.end());
    v.insert(v.end(), ConcatRules.begin(), ConcatRules.end());
    return v;
}();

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

void wrapExpression(ValueType varibaleType, ValueType expressionType, Expression &e)
{
    if (varibaleType == ValueType::Int64)
    {
        switch (expressionType)
        {
        case ValueType::Double64:
            Double64ToInt64(e);
            break;
        case ValueType::Char:
            CharToInt64(e);
            break;
        case ValueType::Bool:
            BoolToInt64(e);
            break;
        default:
            break;
        }
    }
    else if (varibaleType == ValueType::Double64)
    {
        switch (expressionType)
        {
        case ValueType::Char:
            CharToDouble64(e);
            break;
        case ValueType::Bool:
            BoolToDouble64(e);
            break;
        case ValueType::Int64:
            Int64ToDoubl64(e);
            break;
        default:
            break;
        }
    }
    else if (varibaleType == ValueType::Char)
    {
        switch (expressionType)
        {
        case ValueType::Double64:
            Double64ToChar(e);
            break;
        case ValueType::Char:
            BoolToChar(e);
            break;
        case ValueType::Int64:
            Int64ToChar(e);
            break;
        default:
            break;
        }
    }
    else if (varibaleType == ValueType::Bool)
    {
        switch (expressionType)
        {
        case ValueType::Double64:
            Double64ToBool(e);
            break;
        case ValueType::Char:
            CharToBool(e);
            break;
        case ValueType::Int64:
            Int64ToBool(e);
            break;
        default:
            break;
        }
    }
}

void checkCompatibility(ValueType varibaleType, ValueType expressionType, Expression &e)
{
    if (varibaleType == expressionType)
        return;
    auto compatibleTypes = compatibleWith[varibaleType];

    for (auto type : compatibleTypes)
    {
        if (type == expressionType)
        {
            wrapExpression(varibaleType, expressionType, e);
            return;
        }
    }
    throw std::runtime_error(errorMessageBuilder("Cannot assign type : " + ValueTypeToText(expressionType) + " to type : " + ValueTypeToText(varibaleType), e.line));
}

bool isConstantExpression(const Expression &expr)
{

    if (std::holds_alternative<Int64Literal>(expr.node))
    {
        return true;
    }
    else if (std::holds_alternative<BoolLiteral>(expr.node))
    {
        return true;
    }
    else if (std::holds_alternative<Double64Literal>(expr.node))
    {
        return true;
    }
    else if (std::holds_alternative<StringLiteral>(expr.node))
    {
        return true;
    }
    else if (std::holds_alternative<CharLiteral>(expr.node))
    {
        return true;
    }
    else if (std::holds_alternative<Identifier>(expr.node))
    {
        return false;
    }
    else if (std::holds_alternative<CastExpression>(expr.node))
    {
        const CastExpression &ce = std::get<CastExpression>(expr.node);
        return isConstantExpression(*ce.expr);
    }
    else if (std::holds_alternative<UnaryExpression>(expr.node))
    {
        const UnaryExpression &ue = std::get<UnaryExpression>(expr.node);
        return isConstantExpression(*ue.expr);
    }
    else if (std::holds_alternative<BinaryExpression>(expr.node))
    {
        const BinaryExpression &be = std::get<BinaryExpression>(expr.node);
        return isConstantExpression(*be.left) and isConstantExpression(*be.right);
    }
    return false;
}

void wrapConditionalExpression(ValueType expressionType, Expression &e)
{
    if (expressionType == ValueType::Bool)
    {
        return;
    }
    else if (expressionType == ValueType::Char)
    {
        CharToBool(e);
    }
    else if (expressionType == ValueType::Int64)
    {
        Int64ToBool(e);
    }
    else if (expressionType == ValueType::Double64)
    {
        Double64ToBool(e);
    }
    else if (expressionType == ValueType::String)
    {
        StringToBool(e);
    }
}