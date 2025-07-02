#include <iostream>
#include "./lexer/myLexer.h"
#include "./lexer/token.h"
#include "./lexer/utilities.h"
#include <fstream>
#include <cstdlib>

std::string getFileContents()
{
    std::string code, line, location = "OM.jod";
    std::ifstream inputFile(location);

    if (!inputFile.is_open())
    {
        std::cerr << "Error opening file : " << location << std::endl;
        std::exit(1);
    }
    while (std::getline(inputFile, line))
    {
        code += line + '\n';
    }
    inputFile.close();
    return code;
}

int main()
{
    std::cout << "Jai Sri Ram" << std::endl;
    std::string test_string = getFileContents();
    struct myLexer l = myLexer(test_string);
    l.generateTokens();

    for (Token t : l.tokens)
    {
        std::cout << "Type : " << tokenToString(t.type) << " Value : " << tokenValueToString(t.value) << " line : " << t.line << std::endl;
    }
}
