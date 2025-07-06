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
    void parseAssignmentStmt();
    void parseVariableDeclarationStmt();
    void parsePrintStmt();
    std::unique_ptr<Expression> parseExpression(std::initializer_list<TOKEN> stopTokens);
    void generateAst();
    void isNotTheEnd();
    void thisIsAnParsingError(const std::string msg);
    void handleParserErrorIfAny();
    std::list<Token>::iterator consume();
    void consumeToken(std::initializer_list<TOKEN> expectedTypes, const std::string &msg);
    bool myParser::isStopToken(std::initializer_list<TOKEN> stopTokens);
    /////////////////////////
    std::unique_ptr<Expression> parseOrExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseAndExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseBitwiseOrExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseBitwiseAndExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseEqualityExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseRelationalExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseAdditiveExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseMultiplicativeExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parseUnaryExpression(std::initializer_list<TOKEN> stopTokens);
    std::unique_ptr<Expression> myParser::parsePrimaryExpression(std::initializer_list<TOKEN> stopTokens);
};
