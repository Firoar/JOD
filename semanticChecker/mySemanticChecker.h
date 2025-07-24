/*
semantic analyser does
-> Type Checking
-> Scope Checking

Some common semantic errors that may be identified during semantic analysis include:

1)Using an undefined variable or function.
2)Mismatched data types in expressions or assignments.
3)Illegal operations, such as dividing by zero or using an invalid index in an array.
4)Violating language-specific rules, like attempting to access a private member outside of its class.
5)Incorrect usage of functions, such as passing incorrect arguments or forgetting to return a value.

*/
#pragma once
#include <unordered_map>
#include <string>
#include "../parser/myParser.h"
#include "../ast/ast.h"
#include "../error/errorHandle.h"
#include <stdexcept>

struct Symbol
{
    ValueType type;
    int declaredLine;
    Symbol() = default;
    Symbol(ValueType t, int line)
    {
        type = t;
        declaredLine = line;
    }
};

struct Scope
{
    std::unordered_map<std::string, Symbol> symbols;
    std::shared_ptr<Scope> parent;

    // check in current scope only -> for declaration
    bool isDeclaredInCurrentScope(const std::string &variableName)
    {
        return symbols.count(variableName) > 0;
    }

    // recursively checks if declared in any scope -> for assignement
    bool isDeclared(const std::string &variableName)
    {
        if (symbols.count(variableName))
            return true;
        if (parent)
            return parent->isDeclared(variableName);
        return false;
    }

    void addToCurrentScope(const std::string &name, ValueType varType, int line)
    {
        symbols[name] = Symbol(varType, line);
    }

    // recursive lookup through scope chain -> for assignment
    Symbol getDeclaredVariableType(const std::string &variableName)
    {
        auto it = symbols.find(variableName);
        if (it != symbols.end())
        {
            return it->second;
        }
        else if (parent)
        {
            return parent->getDeclaredVariableType(variableName);
        }
        else
        {
            throw std::runtime_error("Variable '" + variableName + "' has not been declared.");
        }
    }
};

struct mySemanticChecker
{
    semanticErrors se = semanticErrors();
    std::shared_ptr<Scope> currentScope;

    mySemanticChecker()
    {
        currentScope = std::make_shared<Scope>();
    }

    std::shared_ptr<Scope> pushNewScope()
    {
        auto newScope = std::make_shared<Scope>();
        newScope->parent = currentScope;
        return newScope;
    }
    void setSemanticError(std::string msg)
    {
        se.semanticError = true;
        se.message = msg;
    }
    void handleSemanticError()
    {
        se.handleSemanticError();
        std::exit(1);
    }

    void check(Statements &statements);
    void checkStatement(Statement &stmt);
    void checkVariableDeclarartionStatement(VariableDeclaration &vd);
    void checkAssignmentSatement(Assignment &asgn);
    void checkPrintStatement(PrintStatement &ps);
    void checkConditionalStatement(ConditionalStatements &cs);
    ValueType checkExpression(Expression &expr);
};
