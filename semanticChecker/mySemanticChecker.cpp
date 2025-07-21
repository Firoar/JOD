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
            }
            else if (op == UnaryOperatorType::BNOT)
            {
                if (!expectedTypes(nextVType, {ValueType::Int64, ValueType::Char, ValueType::Bool}))
                {
                    throw std::runtime_error(errorMessageBuilder("~ is not compatible with given Expression", expr.line));
                }
            }
            else if (op == UnaryOperatorType::NOT)
            {
                if (!expectedTypes(nextVType, {ValueType::Int64, ValueType::Double64, ValueType::Char, ValueType::Bool}))
                {
                    throw std::runtime_error(errorMessageBuilder("! is not compatible with given Expression", expr.line));
                }
            }
            else
            {
                throw std::runtime_error(errorMessageBuilder("Unexpected Unary operator for an Unary Expression", expr.line));
            }
            return nextVType;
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
            const auto &be = std::get<BinaryExpression>(expr.node);
            BinaryOpeartorType op = be.op;
            ValueType leftType = checkExpression(*be.left);
            ValueType rightType = checkExpression(*be.right);

            if (op == BinaryOpeartorType::PLUS)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        return ValueType::Int64;
                    case ValueType::Double64:
                        // convert left to double
                        convertExpression(*be.left, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert right to int64
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Bool:
                        // convert right to int64
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    default:
                        std::string msg = "no match for 'operator +' (operand types 'int64' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        // convert right to double64
                        convertExpression(*be.right, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Double64:
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert right to double64
                        convertExpression(*be.right, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Bool:
                        // convert right to double64
                        convertExpression(*be.right, ValueType::Double64);
                        return ValueType::Double64;
                    default:
                        std::string msg = "no match for 'operator +' (operand types 'double64' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Double64:
                        // convert left to double64
                        convertExpression(*be.left, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Bool:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    default:
                        std::string msg = "no match for 'operator +' (operand types 'bool' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                    switch (rightType)
                    {
                    case ValueType::String:
                        return ValueType::String;
                    case ValueType::Char:
                        // convert right to string
                        convertExpression(*be.right, ValueType::String);
                        return ValueType::String;
                    default:
                        std::string msg = "no match for 'operator +' (operand types 'string' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Double64:
                        // convert left to double64
                        convertExpression(*be.left, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Bool:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::String:
                        // convert left to string
                        convertExpression(*be.left, ValueType::String);
                        return ValueType::String;
                    default:
                        std::string msg = "no match for 'operator +' (operand types 'char' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else
                {
                    throw std::runtime_error(errorMessageBuilder("Unexpected left operand for '+' operator", expr.line));
                }
            }
            else if (op == BinaryOpeartorType::MINUS)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        return ValueType::Int64;
                    case ValueType::Double64:
                        // convert left to double64
                        convertExpression(*be.left, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert right to int64
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Bool:
                        // convert right to int64
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    default:
                        std::string msg = "no match for 'operator -' (operand types 'int64' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        // convert right to double64
                        convertExpression(*be.right, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Double64:
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert right to double64
                        convertExpression(*be.right, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Bool:
                        // convert right to double64
                        convertExpression(*be.right, ValueType::Double64);
                        return ValueType::Double64;
                    default:
                        std::string msg = "no match for 'operator -' (operand types 'double64' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Double64:
                        // convert left to double64
                        convertExpression(*be.left, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert left,right to int64
                        convertExpression(*be.left, ValueType::Int64);
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Bool:
                        // convert left and right to int64
                        convertExpression(*be.left, ValueType::Int64);
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    default:
                        std::string msg = "no match for 'operator -' (operand types 'bool' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                    switch (rightType)
                    {
                    case ValueType::Int64:
                        // convert left to int64
                        convertExpression(*be.left, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Double64:
                        // convert left to double64
                        convertExpression(*be.left, ValueType::Double64);
                        return ValueType::Double64;
                    case ValueType::Char:
                        // convert left and right to int64
                        convertExpression(*be.left, ValueType::Int64);
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    case ValueType::Bool:
                        // convert left and right to int64
                        convertExpression(*be.left, ValueType::Int64);
                        convertExpression(*be.right, ValueType::Int64);
                        return ValueType::Int64;
                    default:
                        std::string msg = "no match for 'operator -' (operand types 'char' and '" + ValueTypeToText(rightType) + "' )";
                        throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                    }
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                    std::string msg = "no match for 'operator -' (operand types 'string' and '" + ValueTypeToText(rightType) + "' )";
                    throw std::runtime_error(errorMessageBuilder(msg, expr.line));
                }
            }
            else if (op == BinaryOpeartorType::AND)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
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

            else if (op == BinaryOpeartorType::BAND)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::BOR)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::DIVIDE)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::EQUAL)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::GREATER_THAN)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::GREATER_THAN_EQUAL)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::LESS_THAN)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::LESS_THAN_EQUAL)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::MODULO)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::MULTIPLY)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::NOT_EQUAL)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::OR)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else if (op == BinaryOpeartorType::XOR)
            {
                if (expectedTypes(leftType, {ValueType::Int64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Double64}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Char}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::Bool}))
                {
                }
                else if (expectedTypes(leftType, {ValueType::String}))
                {
                }
            }
            else
            {
                throw std::runtime_error(errorMessageBuilder("Unexpected Binary operator for an Binary Expression", expr.line));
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