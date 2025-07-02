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