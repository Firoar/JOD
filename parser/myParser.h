#pragma once
#include <list>
#include <vector>
#include "../ast/ast.h"
#include "../lexer/myLexer.h"
#include "../lexer/token.h"
#include "../error/errorHandle.h"

struct myParser
{
    std::list<Token> tokens;
    parsingErrors pe;

    Statements node;

    myParser(std::list<Token> &tok);
    void parseAssignmentStmt();
    void parseReAssignmentStmt(); // a=a+1;
    void parsePrintStmt();
    void parseExpression();

    void generateAst();
};
