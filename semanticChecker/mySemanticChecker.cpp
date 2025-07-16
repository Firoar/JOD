#include "../ast/ast.h"
#include "mySemanticChecker.h"
#include <variant>

void mySemanticChecker::check(const Statements &statements)
{
    try
    {
        for (auto &stmt : statements.statements)
        {
            checkStatement(stmt);
        }
    }
    catch (const std::runtime_error &e)
    {
    }
}

void mySemanticChecker::checkStatement(const Statement &stmt)
{
    if (std::holds_alternative<VariableDeclaration>(stmt.node))
    {
        const auto &varDecl = std::get<VariableDeclaration>(stmt.node);
        checkVariableDeclarartionStatement(varDecl);
    }
    else if (std::holds_alternative<PrintStatement>(stmt.node))
    {
        const auto &ps = std::get<PrintStatement>(stmt.node);
        checkPrintStatement(ps);
    }
    else if (std::holds_alternative<Assignment>(stmt.node))
    {
        const auto &asgn = std::get<Assignment>(stmt.node);
        checkAssignmentSatement(asgn);
    }
    else if (std::holds_alternative<ConditionalStatements>(stmt.node))
    {
        const auto &cs = std::get<ConditionalStatements>(stmt.node);
        checkConditionalStatement(cs);
    }
    else
    {
        throw std::runtime_error("Invalid Statement Type");
    }
}

ValueType mySemanticChecker::checkExpression(const Expression &expr)
{
    try
    {
        if (std::holds_alternative<Int64Literal>(expr.node))
        {
        }
        else if (std::holds_alternative<BoolLiteral>(expr.node))
        {
        }
        else if (std::holds_alternative<Double64Literal>(expr.node))
        {
        }
        else if (std::holds_alternative<StringLiteral>(expr.node))
        {
        }
        else if (std::holds_alternative<CharLiteral>(expr.node))
        {
        }
        else if (std::holds_alternative<Identifier>(expr.node))
        {
        }
        else if (std::holds_alternative<UnaryExpression>(expr.node))
        {
        }
        else if (std::holds_alternative<BinaryExpression>(expr.node))
        {
        }
        else
        {
            throw std::runtime_error("Unknown Expression type");
        }
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error(e.what());
    }
}

void mySemanticChecker::checkVariableDeclarartionStatement(const VariableDeclaration &vd)
{
    try
    {
        const std::string &name = vd.name.value;
        // check if in current scope if u have it
        // if yes => throw error
        // if no => check var type
        /*
          string => only string
          char => only char,integer
          integer => only integer,char,double(convert it),boolean
          double => only double,integer,char,bool
          bool => only bool,integer, double
        */
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error("i");
    }
}

void mySemanticChecker::checkAssignmentSatement(const Assignment &asgn)
{
}

void mySemanticChecker::checkPrintStatement(const PrintStatement &ps)
{
}

void mySemanticChecker::checkConditionalStatement(const ConditionalStatements &cs)
{
}