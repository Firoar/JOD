#pragma once
#include <string>

struct lexicalErrors
{
    bool lexicalError;
    std::string message;

    lexicalErrors();
    void handleLexicalError(int lineNo);
};