#include "../ast/ast.h"
#include "mySemanticChecker.h"
#include "utilities.h"
#include <variant>
#include <unordered_map>

std::unordered_map<ValueType, std::vector<ValueType>> validForAnd = {
    {ValueType::Int64, {ValueType::Int64, ValueType::Double64, ValueType::Char, ValueType::Bool}},
    {ValueType::Double64, {ValueType::Int64, ValueType::Double64, ValueType::Char, ValueType::Bool}},
    {ValueType::Char, {ValueType::Int64, ValueType::Double64, ValueType::Char, ValueType::Bool}},
    {ValueType::Bool, {ValueType::Int64, ValueType::Double64, ValueType::Char, ValueType::Bool}},
    {ValueType::String, {}},
};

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
            return ValueType::Int64;
        }
        else if (std::holds_alternative<BoolLiteral>(expr.node))
        {
            return ValueType::Bool;
        }
        else if (std::holds_alternative<Double64Literal>(expr.node))
        {
            return ValueType::Double64;
        }
        else if (std::holds_alternative<StringLiteral>(expr.node))
        {
            return ValueType::String;
        }
        else if (std::holds_alternative<CharLiteral>(expr.node))
        {
            return ValueType::Char;
        }
        else if (std::holds_alternative<Identifier>(expr.node))
        {
            // recursively check scope and return type
        }
        else if (std::holds_alternative<UnaryExpression>(expr.node))
        {

            /*
                + => int,double,string,char,bool
                - => int,double,bool,char
                ~ => int,char,bool
                ! => int,double,char,bool
            */
            try
            {
                const auto &ue = std::get<UnaryExpression>(expr.node);
                ValueType nextVType = checkExpression(*ue.expr);
                UnaryOperatorType op = ue.op;
                if (op == UnaryOperatorType::PLUS)
                {
                    if (!expectedTypes(nextVType, {ValueType::Int64, ValueType::Double64, ValueType::String, ValueType::Char, ValueType::Bool}))
                    {
                        throw std::runtime_error(errorMessageBuilder("+ is not compatible with given Expression", expr.line));
                    }
                }
                else if (op == UnaryOperatorType::MINUS)
                {
                    if (!expectedTypes(nextVType, {ValueType::Int64, ValueType::Double64, ValueType::Bool, ValueType::Char}))
                    {
                        throw std::runtime_error(errorMessageBuilder("- is not compatible with given Expression", expr.line));
                    }
                    if (nextVType == ValueType::Char)
                    {
                        CharToInt64(*ue.expr);
                        nextVType = ValueType::Int64;
                    }
                    else if (nextVType == ValueType::Bool)
                    {
                        BoolToInt64(*ue.expr);
                        nextVType = ValueType::Int64;
                    }
                }
                else if (op == UnaryOperatorType::BNOT)
                {
                    if (!expectedTypes(nextVType, {ValueType::Int64, ValueType::Char, ValueType::Bool}))
                    {
                        throw std::runtime_error(errorMessageBuilder("~ is not compatible with given Expression", expr.line));
                    }
                    if (nextVType != ValueType::Int64)
                    {
                        switch (nextVType)
                        {
                        case ValueType::Char:
                            CharToInt64(*ue.expr);
                            nextVType = ValueType::Int64;
                            break;

                        case ValueType::Bool:
                            BoolToInt64(*ue.expr);
                            nextVType = ValueType::Int64;
                            break;
                        }
                    }
                }
                else if (op == UnaryOperatorType::NOT)
                {
                    if (!expectedTypes(nextVType, {ValueType::Int64, ValueType::Double64, ValueType::Char, ValueType::Bool}))
                    {
                        throw std::runtime_error(errorMessageBuilder("! is not compatible with given Expression", expr.line));
                    }
                    if (nextVType != ValueType::Bool)
                    {
                        switch (nextVType)
                        {
                        case ValueType::Char:
                            CharToBool(*ue.expr);
                            nextVType = ValueType::Bool;
                            break;

                        case ValueType::Int64:
                            Int64ToBool(*ue.expr);
                            nextVType = ValueType::Bool;
                            break;
                        case ValueType::Double64:
                            Double64ToBool(*ue.expr);
                            nextVType = ValueType::Bool;
                            break;
                        }
                    }
                }
                else
                {
                    throw std::runtime_error(errorMessageBuilder("Unexpected Unary operator for an Unary Expression", expr.line));
                }
                return nextVType;
            }
            catch (const std::runtime_error &e)
            {
                throw std::runtime_error(e.what());
            }
        }

        else if (std::holds_alternative<BinaryExpression>(expr.node))
        {
            /*
                BinaryOpeartorType
                {
                    PLUS,
                    MINUS,
                    AND,
                    OR,
                    BAND,
                    BOR,
                    XOR,
                    MULTIPLY,
                    DIVIDE,
                    MODULO,
                    LESS_THAN,
                    LESS_THAN_EQUAL,
                    GREATER_THAN,
                    GREATER_THAN_EQUAL,
                    EQUAL,
                    NOT_EQUAL,
                };
            */
            try
            {
                const auto &be = std::get<BinaryExpression>(expr.node);
                BinaryOpeartorType op = be.op;
                ValueType leftType = checkExpression(*be.left);
                ValueType rightType = checkExpression(*be.right);

                auto rulesVector = getOperatorRules(op);
                for (auto rule : rulesVector)
                {
                    if (rule.lhs == leftType and rule.rhs == rightType)
                    {
                        rule.conversionFn(*be.left, *be.right);
                        return rule.result;
                    }
                }
            }
            catch (const std::runtime_error &e)
            {
                throw std::runtime_error(e.what());
            }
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

        if (!currentScope->hasAlreadyBeenDeclared(name))
        {
            throw std::runtime_error(errorMessageBuilder(name + " has been declared already", vd.line));
        }
        currentScope->addToCurrentScope(name, vd.typeName, vd.line);
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error(e.what());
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