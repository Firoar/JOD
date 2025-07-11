#include "../ast/ast.h"
#include "mySemanticChecker.h"
#include <variant>

void mySemanticChecker::check(const Statements &statements)
{
    for (auto &stmt : statements.statements)
    {
        checkStatement(stmt);
    }
}

void mySemanticChecker::checkStatement(const Statement &stmt)
{
    if (std::holds_alternative<VariableDeclaration>(stmt.node))
    {
        const auto &varDecl = std::get<VariableDeclaration>(stmt.node);
        checkVariableDeclarartionStatement(varDecl);
    }
}

void mySemanticChecker::checkExpression(const Expression &expr)
{
}

void mySemanticChecker::checkVariableDeclarartionStatement(const VariableDeclaration &vd)
{
    try
    {
        const std::string &name = vd.name.value;
        }
    catch (const std::runtime_error &e)
    {
    }
}
