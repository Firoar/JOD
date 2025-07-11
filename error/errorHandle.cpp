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

void parsingErrors::handleParsingError()
{
    std::cerr << "Error  : " << message << std::endl;
}

semanticErrors::semanticErrors()
{
    semanticError = false;
    message = "";
}

void semanticErrors::handleSemanticError()
{
    std::cerr << "Error  : " << message << std::endl;
}