#include <list>
#include "../lexer/token.h"
#include "../ast/ast.h"
#include "myParser.h"
#include <iterator>
#include <list>
#include <vector>
#include "utilities.h"
#include "utilities.h"
#include <utility>

myParser::myParser(std::list<Token> &tokns)
{
    tokens = tokns;
}
std::list<Token>::iterator myParser::consume()
{
    if (tokens.empty())
    {
        return tokens.end();
    }
    tokens.pop_front();
    return tokens.begin();
}
void myParser::isNotTheEnd()
{
    auto it = tokens.begin();
    if (it == tokens.end() or ((it->type) == TOKEN::_EOF))
    {
        throw std::runtime_error("Reached End during Parsing");
    }
}

void myParser::handleParserErrorIfAny()
{
    if (pe.parsingError)
    {
        pe.handleParsingError();
        std::exit(1);
    }
}
void myParser::thisIsAnParsingError(std::string msg)
{
    pe.parsingError = true;
    pe.message = msg;
}
void myParser::parseAssignmentStmt()
{
    // auto it = tokens.begin();
    // auto type = it; // int64,double64,char,bool,string
    // if (isValidVariableType(*it))
    // {
    //     }
    // auto id = std::next(it, 1);
    // auto assign = std::next(it std::cerr << "Error at line : " << t.line << std::endl;, 2);

    // auto semicolon = std::next(it, 3);
    // std::vector<std::pair<std::list<Token>::iterator, TOKEN>> valid = {
    //     {},
    //     {id, TOKEN::IDENTIFIER},
    //     {assign, TOKEN::ASSIGNMENT},
    //     {},
    //     {semicolon, TOKEN::SEMICOLON},

    // };
}

void myParser::parseVariableDeclarationStmt()
{
    try
    {
        isNotTheEnd();
        auto it = tokens.begin();
        ValueType vt;
        if (isValidVariableType(*it))
        {
            vt = getValueType(*it);
            it = consume();
        }
        isNotTheEnd();
        Identifier id;
        if (isValidIdentifierType(*it))
        {
            id.value = std::get<std::string>(it->value);
            it = consume();
        }
        isNotTheEnd();
        VariableDeclaration vd;
        if (it->type == TOKEN::ASSIGNMENT)
        {
            it = consume();
            vd.typeName = vt;
            vd.name = id;
            vd.initializer = parseExpression();
        }
        Statement st;
        st.node = std::move(vd); // here vd has smart pointer, so i cant copy it directly instead i can copy it by giving it ownership by move()
        allStatementsNode.statements.push_back(st);

        if (isNotSemiColon(*it))
        {
            throw std::runtime_error("Expected ';' after variable declaration");
        }

        consume(); // consume ;
    }
    catch (const std::runtime_error &e)
    {
        thisIsAnParsingError(e.what());
    }
}

void myParser::parseReAssignmentStmt()
{
}
void myParser::parsePrintStmt()
{
}
std::unique_ptr<Expression> myParser::parseExpression()
{
    std::unique_ptr<Expression> expressionPtr = nullptr;
    isNotTheEnd();
    auto it = tokens.begin();
    while (isNotSemiColon(*it))
    {
    }
    return expressionPtr;
}

void myParser::generateAst()
{
    while (!tokens.empty())
    {
        Token currentToken = tokens.front();

        if (isValidVariableType(currentToken))
        {
            // curr =int
            // curr+1 = identifier
            // curr+2 assigment
            // curr+3 expression
            // curr+4 ;
            // try
            // {
            // parse variable declaration
            // }
            // catch (const std::runtime_error &e)
            // {
            // }
            parseVariableDeclarationStmt();
        }
        else if (isSameType(currentToken.type, TOKEN::IDENTIFIER))
        {
            // curr  identifier  curr+1 assignement curr+2 Expression curr+3 ;
            // curr identifier  curr+1 Increment/Decrement curr+2 ;
        }
        else if (isSameType(currentToken.type, TOKEN::PRINT))
        {
            // curr print
            // curr+2 (
            // curr+3 expression
            // curr+4 )
            // curr+5 ;
        }
    }
}