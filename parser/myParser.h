#pragma once
#include <list>
#include <vector>
#include <iterator>
#include <string>
#include "../ast/ast.h"
#include "../lexer/myLexer.h"
#include "../lexer/token.h"
#include "../error/errorHandle.h"

struct myParser
{
    std::list<Token> tokens;
    parsingErrors pe;

    Statements allStatementsNode;

    myParser(std::list<Token> &tok);
    void parseAssignmentStmt();
    void parseReAssignmentStmt(); // a=a+1;
    void parsePrintStmt();
    std::unique_ptr<Expression> parseExpression();
    void generateAst();
    void parseVariableDeclarationStmt();
    void isNotTheEnd();
    void thisIsAnParsingError(std::string msg);
    void handleParserErrorIfAny();
    std::list<Token>::iterator consume();
};
