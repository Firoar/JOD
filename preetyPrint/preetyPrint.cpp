#include "preetyPrint.h"
#include "../lexer/token.h"
#include "../parser/myParser.h"
#include "../semanticChecker/utilities.h"
#include <string>
#include <variant>
#include <cassert>
#include <list>
#include <iostream>

std::string tokenToString(TOKEN t)
{
    switch (t)
    {
    // keywords
    case TOKEN::INT64:
        return "INT64";
    case TOKEN::DOUBLE64:
        return "DOUBLE64";
    case TOKEN::BOOL:
        return "BOOL";
    case TOKEN::STRING:
        return "STRING";
    case TOKEN::CHAR:
        return "CHAR";
    case TOKEN::TRUE:
        return "TRUE";
    case TOKEN::FALSE:
        return "FALSE";
    case TOKEN::PRINT:
        return "PRINT";
    case TOKEN::IF:
        return "IF";
    case TOKEN::ELIF:
        return "ELIF";
    case TOKEN::ELSE:
        return "ELSE";

    // logical / bitwise operators
    case TOKEN::AND:
        return "AND";
    case TOKEN::XOR:
        return "XOR";
    case TOKEN::OR:
        return "OR";
    case TOKEN::NOT:
        return "NOT";
    case TOKEN::EQUAL:
        return "EQUAL";
    case TOKEN::NOT_EQUAL:
        return "NOT_EQUAL";
    case TOKEN::LESS_THAN:
        return "LESS_THAN";
    case TOKEN::LESS_THAN_EQUAL:
        return "LESS_THAN_EQUAL";
    case TOKEN::GREATER_THAN:
        return "GREATER_THAN";
    case TOKEN::GREATER_THAN_EQUAL:
        return "GREATER_THAN_EQUAL";
    case TOKEN::BOR:
        return "BOR";
    case TOKEN::BAND:
        return "BAND";
    case TOKEN::BNOT:
        return "BNOT";

    // arithmetic operators
    case TOKEN::PLUS:
        return "PLUS";
    case TOKEN::MINUS:
        return "MINUS";
    case TOKEN::MULTIPLY:
        return "MULTIPLY";
    case TOKEN::DIVIDE:
        return "DIVIDE";
    case TOKEN::MODULO:
        return "MODULO";

    // punctuation
    case TOKEN::PARENTHESIS_LEFT:
        return "PARENTHESIS_LEFT";
    case TOKEN::PARENTHESIS_RIGHT:
        return "PARENTHESIS_RIGHT";
    case TOKEN::CURLY_LEFT:
        return "CURLY_LEFT";
    case TOKEN::CURLY_RIGHT:
        return "CURLY_RIGHT";
    case TOKEN::ASSIGNMENT:
        return "ASSIGNMENT";
    case TOKEN::SEMICOLON:
        return "SEMICOLON";

    // quotes
    case TOKEN::SINGLE_QUOTE:
        return "SINGLE_QUOTE";
    case TOKEN::DOUBLE_QUOTE:
        return "DOUBLE_QUOTE";

    // identifiers and literals
    case TOKEN::IDENTIFIER:
        return "IDENTIFIER";
    case TOKEN::NUMBER:
        return "NUMBER";

    case TOKEN::_EOF:
        return "_EOF";

    // fallback
    case TOKEN::UNKNOWN:
        return "UNKNOWN";
    }

    // Should never get here
    return "UNKNOWN";
}

std::string tokenValueToString(std::variant<std::string, int64_t, double, char, bool> val)
{
    return std::visit([](auto &&arg) -> std::string
                      {
        using T = std::decay_t<decltype(arg)>;
        if constexpr (std::is_same_v<T, std::string>)
        {
            return arg;
        }
        else if constexpr (std::is_same_v<T, int64_t>)
        {
            return std::to_string(arg);
        }
        else if constexpr (std::is_same_v<T, double>)
        {
            return std::to_string(arg);
        }
        else if constexpr (std::is_same_v<T, char>)
        {
            return std::string(1, arg);
        }
        else if constexpr (std::is_same_v<T, bool>)
        {
            return std::string(1, arg);
        }
        else
        {
            return "UNKNOWN";
        } }, val);
}

void preetyPrintTokens(std::list<Token> &tokens)
{
    for (Token t : tokens)
    {
        std::cout << "Type : " << tokenToString(t.type) << " Value : " << tokenValueToString(t.value) << " line : " << t.line << std::endl;
    }
}

void preetyPrintSingleToken(Token &t)
{
    std::cout << "Type : " << tokenToString(t.type) << " Value : " << tokenValueToString(t.value) << " line : " << t.line << std::endl;
}

std::string printSpace(int times)
{
    std::string space = "";
    for (int i = 1; i <= times; i++)
    {
        space += " ";
    }
    return space;
}

void preetyPrintIdentifier(Identifier &id, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<Identifier> " << id.value << " </Identifier>" << std::endl;
}

void preetyPrintInt64Literal(Int64Literal &i64, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<Int64> " << i64.value << " </Int64>" << std::endl;
}

void preetyPrintBoolLiteral(BoolLiteral &b, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<Bool> " << b.value << " </Bool>" << std::endl;
}

void preetyPrintDouble64Literal(Double64Literal &d64, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<Double64> " << d64.value << " </Double64>" << std::endl;
}

void preetyPrintCharLiteral(CharLiteral &c, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<Char> " << c.value << " </Char>" << std::endl;
}

void preetyPrintStringLiteral(StringLiteral &s, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<String> " << s.value << " </String>" << std::endl;
}

void preetyPrintBinaryOperatorType(BinaryOpeartorType bop, int spaceValue)
{
    std::string op = "NOT_FOUND";
    if (bop == BinaryOpeartorType::AND)
        op = "&&";
    else if (bop == BinaryOpeartorType::BAND)
        op = "&";
    else if (bop == BinaryOpeartorType::BOR)
        op = "|";
    else if (bop == BinaryOpeartorType::DIVIDE)
        op = "/";
    else if (bop == BinaryOpeartorType::EQUAL)
        op = "==";
    else if (bop == BinaryOpeartorType::GREATER_THAN)
        op = ">";
    else if (bop == BinaryOpeartorType::GREATER_THAN_EQUAL)
        op = ">=";
    else if (bop == BinaryOpeartorType::LESS_THAN)
        op = "<";
    else if (bop == BinaryOpeartorType::LESS_THAN_EQUAL)
        op = "<=";
    else if (bop == BinaryOpeartorType::MINUS)
        op = "-";
    else if (bop == BinaryOpeartorType::MODULO)
        op = "%";
    else if (bop == BinaryOpeartorType::MULTIPLY)
        op = "*";
    else if (bop == BinaryOpeartorType::NOT_EQUAL)
        op = "!=";
    else if (bop == BinaryOpeartorType::OR)
        op = "||";
    else if (bop == BinaryOpeartorType::PLUS)
        op = "+";
    else if (bop == BinaryOpeartorType::XOR)
        op = "^";

    std::cout << printSpace(spaceValue) << "<BinaryOperator> " << op << " </BinaryOperator>" << std::endl;
}

void preetyPrintUnaryOperatorType(UnaryOperatorType uop, int spaceValue)
{
    std::string op = "NOT_FOUND";
    if (uop == UnaryOperatorType::BNOT)
        op = "~";
    else if (uop == UnaryOperatorType::MINUS)
        op = "-";
    else if (uop == UnaryOperatorType::NOT)
        op = "!";
    else if (uop == UnaryOperatorType::PLUS)
        op = "+";

    std::cout << printSpace(spaceValue) << "<UnaryOperator> " << op << " </UnaryOperator>" << std::endl;
}

void preetyPrintBinaryExpression(BinaryExpression &be, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<BinaryExpression>" << std::endl;
    if (be.left)
    {
        preetyPrintExpression(*be.left, spaceValue + 3);
    }
    preetyPrintBinaryOperatorType(be.op, spaceValue + 3);
    if (be.right)
    {
        preetyPrintExpression(*be.right, spaceValue + 3);
    }
    std::cout << printSpace(spaceValue) << "</BinaryExpression>" << std::endl;
}

void preetyPrintUnaryExpression(UnaryExpression &ue, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<UnaryExpression>" << std::endl;
    preetyPrintUnaryOperatorType(ue.op, spaceValue + 3);
    if (ue.expr)
    {
        preetyPrintExpression(*ue.expr, spaceValue + 3);
    }
    std::cout << printSpace(spaceValue) << "</UnaryExpression>" << std::endl;
}

void preetyPrintValueType(ValueType &vt, int spaceValue)
{
    std::string val;
    if (vt == ValueType::Bool)
        val = "BOOL";
    else if (vt == ValueType::Char)
        val = "CHAR";
    else if (vt == ValueType::Double64)
        val = "DOUBLE64";
    else if (vt == ValueType::Int64)
        val = "INT64";
    else if (vt == ValueType::String)
        val = "STRING";
    std::cout << printSpace(spaceValue) << "<ValueType> " << val << " </ValueType>" << std::endl;
}

void preetyPrintCastExpression(CastExpression &ce, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<Cast type=" << ValueTypeToText(ce.targetType) << ">" << std::endl;
    preetyPrintExpression(*ce.expr, spaceValue + 3);
    std::cout << printSpace(spaceValue) << "</Cast>" << std::endl;
}

void preetyPrintExpression(Expression &e, int spaceValue)
{
    if (std::holds_alternative<BinaryExpression>(e.node))
    {
        preetyPrintBinaryExpression(std::get<BinaryExpression>(e.node), spaceValue);
    }
    else if (std::holds_alternative<UnaryExpression>(e.node))
    {
        preetyPrintUnaryExpression(std::get<UnaryExpression>(e.node), spaceValue);
    }
    else if (std::holds_alternative<Identifier>(e.node))
    {
        preetyPrintIdentifier(std::get<Identifier>(e.node), spaceValue);
    }
    else if (std::holds_alternative<StringLiteral>(e.node))
    {
        preetyPrintStringLiteral(std::get<StringLiteral>(e.node), spaceValue);
    }
    else if (std::holds_alternative<CharLiteral>(e.node))
    {
        preetyPrintCharLiteral(std::get<CharLiteral>(e.node), spaceValue);
    }
    else if (std::holds_alternative<BoolLiteral>(e.node))
    {
        preetyPrintBoolLiteral(std::get<BoolLiteral>(e.node), spaceValue);
    }
    else if (std::holds_alternative<Double64Literal>(e.node))
    {
        preetyPrintDouble64Literal(std::get<Double64Literal>(e.node), spaceValue);
    }
    else if (std::holds_alternative<Int64Literal>(e.node))
    {
        preetyPrintInt64Literal(std::get<Int64Literal>(e.node), spaceValue);
    }
    else if (std::holds_alternative<CastExpression>(e.node))
    {
        preetyPrintCastExpression(std::get<CastExpression>(e.node), spaceValue);
    }
}

void preetyPrintAssignment(Assignment &as, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<Assignment>" << std::endl;
    preetyPrintIdentifier(as.left, spaceValue + 3);
    if (as.right)
    {
        preetyPrintExpression(*as.right, spaceValue + 3);
    }
    std::cout << printSpace(spaceValue) << "</Assignment>" << std::endl;
}

void preetyPrintVariableDeclaration(VariableDeclaration &vd, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<VariableDeclaration>" << std::endl;
    preetyPrintValueType(vd.typeName, spaceValue + 3);
    preetyPrintIdentifier(vd.name, spaceValue + 3);
    if (vd.initializer)
    {
        preetyPrintExpression(*vd.initializer, spaceValue + 3);
    }
    std::cout << printSpace(spaceValue) << "</VariableDeclaration>" << std::endl;
}

void preetyPrintPrintStatement(PrintStatement &ps, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<PrintStatement>" << std::endl;
    if (ps.expression)
    {
        preetyPrintExpression(*ps.expression, spaceValue + 3);
    }
    std::cout << printSpace(spaceValue) << "</PrintStatement>" << std::endl;
}

void preetyPrintIfStatement(ConditionalStatements::IfScope &is, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<IfScope>" << std::endl;
    std::cout << printSpace(spaceValue + 3) << "<Condition>" << std::endl;
    if (is.expression)
    {
        preetyPrintExpression(*is.expression, spaceValue + 6);
    }
    std::cout << printSpace(spaceValue + 3) << "</Condition>" << std::endl;
    std::cout << printSpace(spaceValue + 3) << "<Body>" << std::endl;
    preetyPrintStatements(is.body, spaceValue + 3 + 3);
    std::cout << printSpace(spaceValue + 3) << "</Body>" << std::endl;
    std::cout << printSpace(spaceValue) << "</IfScope>" << std::endl;
}

void preetyPrintElifStatement(ConditionalStatements::ElifScope &elif, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<ElifScope>" << std::endl;
    std::cout << printSpace(spaceValue + 3) << "<Condition>" << std::endl;
    if (elif.expression)
    {
        preetyPrintExpression(*elif.expression, spaceValue + 3 + 3);
    }
    std::cout << printSpace(spaceValue + 3) << "</Condition>" << std::endl;
    std::cout << printSpace(spaceValue + 3) << "<Body>" << std::endl;
    preetyPrintStatements(elif.body, spaceValue + 3 + 3);
    std::cout << printSpace(spaceValue + 3) << "</Body>" << std::endl;
    std::cout << printSpace(spaceValue) << "</ElifScope>" << std::endl;
}

void preetyPrintElseStatement(ConditionalStatements::ElseScope &els, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<ElseScope>" << std::endl;
    std::cout << printSpace(spaceValue + 3) << "<Body>" << std::endl;
    preetyPrintStatements(els.body, spaceValue + 3 + 3);
    std::cout << printSpace(spaceValue + 3) << "</Body>" << std::endl;
    std::cout << printSpace(spaceValue) << "</ElseScope>" << std::endl;
}

void preetyPrintConditionalStatements(ConditionalStatements &cstmts, int spaceValue)
{
    std::cout << printSpace(spaceValue) << "<ConditionalStatement>" << std::endl;
    preetyPrintIfStatement(cstmts.ifScope, spaceValue + 3);
    for (auto &elifs : cstmts.elifScope)
    {
        preetyPrintElifStatement(elifs, spaceValue + 3);
    }
    for (auto &els : cstmts.elseScope)
    {
        preetyPrintElseStatement(els, spaceValue + 3);
    }
    std::cout << printSpace(spaceValue) << "</ConditionalStatement>" << std::endl;
}

void preetyPrintStatement(Statement &st, int spaceValue)
{
    if (std::holds_alternative<Assignment>(st.node))
    {
        std::cout << std::endl;
        preetyPrintAssignment(std::get<Assignment>(st.node), spaceValue);
        std::cout << std::endl;
    }
    else if (std::holds_alternative<VariableDeclaration>(st.node))
    {
        std::cout << std::endl;
        preetyPrintVariableDeclaration(std::get<VariableDeclaration>(st.node), spaceValue);
        std::cout << std::endl;
    }
    else if (std::holds_alternative<PrintStatement>(st.node))
    {
        std::cout << std::endl;
        preetyPrintPrintStatement(std::get<PrintStatement>(st.node), spaceValue);
        std::cout << std::endl;
    }
    else if (std::holds_alternative<ConditionalStatements>(st.node))
    {
        std::cout << std::endl;
        preetyPrintConditionalStatements(std::get<ConditionalStatements>(st.node), spaceValue);
        std::cout << std::endl;
    }
    else
    {
        std::cout << std::endl;
        std::cout << "NOT FOUND APPROPRIATE STATEMENT" << std::endl;
        std::cout << std::endl;
    }
}

void preetyPrintStatements(Statements &sts, int spaceValue)
{
    for (auto &st : sts.statements)
    {
        preetyPrintStatement(st, spaceValue);
    }
}
