#include "myLexer.h"
#include "token.h"
#include <cstdlib>
#include "utilities.h"
#include <string>
#include <vector>
#include "../error/errorHandle.h"
#include "myLexer.h"

myLexer::myLexer(std::string &s)
{
    code = s;
    lines = 0;
}

void myLexer::addToken(const Token &t)
{
    tokens.push_back(t);
}

void myLexer::incrementLine()
{
    lines += 1;
}

int myLexer::getLineNo()
{
    return lines;
}

bool myLexer::noLexicalError()
{
    return not(le.lexicalError);
}
void myLexer::thisIsAnLexicalError(const std::string &msg)
{
    le.lexicalError = true;
    le.message = msg;
}
void myLexer::handleLexicalErrorIfAny()
{
    if (!noLexicalError())
    {
        le.handleLexicalError(getLineNo());
        std::exit(1);
    }
}

void myLexer::generateTokens()
{
    std::string &s = code;
    size_t length = code.size();

    size_t currentPointer = 0;
    size_t endPointer = length;

    while (isNotAtEnd(currentPointer, endPointer) and noLexicalError())
    {
        const char c = getCurrentLetter(s, currentPointer);
        if (isSpace(c))
        {
            incrementPointer(currentPointer);
            continue;
        }
        else if (isNewLine(c))
        {
            incrementPointer(currentPointer);
            incrementLine();
            continue;
        }
        else if (isName(c))
        {
            std::string word = getWord(s, currentPointer, endPointer);
            TOKEN tokenType = getWordTokenType(word);
            Token t = Token(tokenType, word, getLineNo());
            addToken(t);
        }
        else if (isNumeric(c))
        {
            auto output = getNumber(s, currentPointer, endPointer);
            if (std::holds_alternative<int64_t>(output))
            {
                TOKEN tokenType = TOKEN::INT64;
                Token t = Token(tokenType, std::get<int64_t>(output), getLineNo());
                addToken(t);
            }
            else if (std::holds_alternative<double>(output))
            {
                TOKEN tokenType = TOKEN::DOUBLE64;
                Token t = Token(tokenType, std::get<double>(output), getLineNo());
                addToken(t);
            }
            else
            {
                // handle  error
                thisIsAnLexicalError("Error : " + std::get<std::string>(output));
            }
        }
        else if (isOperator(c))
        {
            TOKEN tokenType = getOperatorTokenType(c);
            Token t = Token(tokenType, c, getLineNo());
            addToken(t);
            incrementPointer(currentPointer);
        }
        else
        {
            // handle error
            thisIsAnLexicalError("Error : no tokens Matched \"" + std::string(1, c) + "\"");
        }
    }

    handleLexicalErrorIfAny();
}
