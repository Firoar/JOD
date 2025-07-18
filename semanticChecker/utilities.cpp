#include "utilities.h"
#include "../ast/ast.h"
#include <string>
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