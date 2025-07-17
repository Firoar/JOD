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
#include <unordered_map>
#include <string>
#include "../parser/myParser.h"
#include "../ast/ast.h"
#include "../error/errorHandle.h"

struct Symbol
{
    ValueType type;
    int declaredLine;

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

    bool hasAlreadyBeenDeclared(std::string variableName)
    {
        return symbols.count(variableName) > 0;
    }
    void addToCurrentScope(const std::string &name, ValueType varType, int line)
    {
        symbols[name] = Symbol(varType, line);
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

    void check(const Statements &statements);
    void checkStatement(const Statement &stmt);
    void checkVariableDeclarartionStatement(const VariableDeclaration &vd);
    void checkAssignmentSatement(const Assignment &asgn);
    void checkPrintStatement(const PrintStatement &ps);
    void checkConditionalStatement(const ConditionalStatements &cs);
    ValueType checkExpression(const Expression &expr);
};
