#include <iostream>
#include "./lexer/myLexer.h"
#include "./lexer/token.h"
#include "./parser/myParser.h"
#include "./preetyPrint/preetyPrint.h"
#include "./semanticChecker/mySemanticChecker.h"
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

    preetyPrintTokens(l.tokens);

    std::cout << "***************************************" << std::endl;
    std::cout << "Started parsing" << std::endl;
    struct myParser p = myParser(l.tokens);
    p.generateAst();

    std::cout << "Finished parsing" << std::endl;
    std::cout << "***************************************" << std::endl;

    std::cout << "Starting semantic checking" << std::endl;
    struct mySemanticChecker sc = mySemanticChecker();
    sc.check(p.allStatementsNode);
    std::cout << "Finished semantic checking" << std::endl;

    preetyPrintStatements(p.allStatementsNode);
}
