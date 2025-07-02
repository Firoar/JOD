#pragma once
#include <vector>
#include <string>
#include "token.h"
#include "../error/errorHandle.h"
#include <list>

struct myLexer
{
    std::string code;
    int lines;
    std::list<Token> tokens;
    lexicalErrors le;

    myLexer(std::string &s);
    void addToken(const Token &t);
    void incrementLine();
    int getLineNo();
    void generateTokens();
    bool noLexicalError();
    void thisIsAnLexicalError(const std::string &msg);
    void handleLexicalErrorIfAny();
};
