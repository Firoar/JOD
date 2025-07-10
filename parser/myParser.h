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
    std::list<Token>::iterator current;
    parsingErrors pe;

    Statements allStatementsNode;

    myParser(std::list<Token> &tok);
    std::string errorMsgBuilder(std::string msg);
    Statement parseAssignmentStmt();
    Statement parseVariableDeclarationStmt();
    Statement parseIfStatement();
    Statements parseBody(std::initializer_list<TOKEN> stopTokens);
    Statement parsePrintStmt();
    std::unique_ptr<Expression> parseExpression(std::initializer_list<TOKEN> stopTokens);
    void generateAst();
    void isNotTheEnd();
    void thisIsAnParsingError(const std::string msg);
    void handleParserErrorIfAny();
    std::list<Token>::iterator consume();
    void consumeToken(std::initializer_list<TOKEN> expectedTypes, const std::string &msg);
    bool isStopToken(std::initializer_list<TOKEN> stopTokens);
    Statement parseSingleStatement();
    /////////////////////////
    std::unique_ptr<Expression> parseOrExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseAndExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseBitwiseOrExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseBitwiseAndExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseEqualityExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseRelationalExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseAdditiveExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseMultiplicativeExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parseUnaryExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> parsePrimaryExpression(std::initializer_list<TOKEN> stopTokens);
};
