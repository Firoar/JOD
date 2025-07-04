#include <iostream>
#include "errorHandle.h"

lexicalErrors::lexicalErrors()
{
    lexicalError = false;
    message = "";
}

void lexicalErrors::handleLexicalError(int lineNo)
{
    std::cerr << "Error at line : " << lineNo << std::endl;
    std::cerr << message << std::endl;
}

parsingErrors::parsingErrors()
{
    parsingError = false;
    message = "";
}

void parsingErrors::handleParsingError(Token t)
{
    std::cerr << "Error at line : " << t.line << std::endl;
    std::cerr << message << std::endl;
}