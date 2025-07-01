#include <iostream>
#include "./lexer/lexer.h"
#include "./lexer/token.h"
#include "./lexer/utilities.h"
#include <vector>

int main()
{
    std::cout << "Jai Sri Ram" << std::endl;
    std::string test_string = "var ram=101;print(ram);";
    std::vector<Token> tokens = lexer(test_string);

    for (auto it : tokens)
    {
        std::cout << "Type : " << tokenToString(it.type) << " Value : " << tokenValueToString(it.value) << std::endl;
    }
}