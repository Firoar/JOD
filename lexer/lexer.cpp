#include "lexer.h"
#include "token.h"
#include "utilities.h"
#include <vector>

std::vector<Token> lexer(const std::string &s)
{
    std::vector<Token> tokens;
    size_t length = s.size();

    size_t currentPointer = 0;
    size_t nextPointer;
    size_t endPointer = length;

    while (isNotAtEnd(currentPointer, endPointer))
    {
        const char c = getCurrentLetter(s, currentPointer);
        if (isSpace(c))
        {
            incrementPointer(currentPointer);
            continue;
        }
        else if (isName(c))
        {
            std::string word = getWord(s, currentPointer, endPointer);
            TOKEN tokenType = getWordTokenType(word);

            appendNewToken(tokens, tokenType, word);
        }
        else if (isNumeric(c))
        {
            double number = getNumber(s, currentPointer, endPointer);
            TOKEN tokenType = getNumberTokenType();
            appendNewToken(tokens, tokenType, number);
        }
        else if (isOperator(c))
        {
            TOKEN tokenType = getOperatorTokenType(c);
            appendNewToken(tokens, tokenType, c);
            incrementPointer(currentPointer);
        }
    }
    return tokens;
}
