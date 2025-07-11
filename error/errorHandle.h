#pragma once
#include <string>
#include "../lexer/token.h"

struct lexicalErrors
{
    bool lexicalError;
    std::string message;

    lexicalErrors();
    void handleLexicalError(int lineNo);
};

struct parsingErrors
{
    bool parsingError;
    std::string message;

    parsingErrors();
    void handleParsingError();
};

struct semanticErrors
{
    bool semanticError;
    std::string message;
    semanticErrors();
    void handleSemanticError();
};