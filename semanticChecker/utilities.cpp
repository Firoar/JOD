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
