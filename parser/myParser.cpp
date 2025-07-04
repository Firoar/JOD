#include <list>
#include "../lexer/token.h"
#include "../lexer/token.h"
#include "../ast/ast.h"
#include "myParser.h"
#include <iterator>

#include "utilities.h"

myParser::myParser(std::list<Token> &tokns)
{
    tokens = tokns;
}
void myParser::parseAssignmentStmt()
{
    // auto it = tokens.begin();
    // auto type = it;
    // auto id = std::next(it, 1);
    // auto assign = std::next(it, 2);
}
void myParser::parseReAssignmentStmt()
{
}
void myParser::parsePrintStmt()
{
}
void myParser::parseExpression()
{
}

void myParser::generateAst()
{
    while (!tokens.empty())
    {
        Token currentToken = tokens.front();

        if (isSameType(currentToken.type, TOKEN::INT64, TOKEN::DOUBLE64, TOKEN::BOOL, TOKEN::STRING, TOKEN::CHAR))
        {
            // curr =int
            // curr+1 = identifier
            // curr+2 assigment
            // curr+3 expression
            // curr+4 ;
            try
            {
                // parse variable declaration
            }
            catch (const std::runtime_error &e)
            {
            }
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