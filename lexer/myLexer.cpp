#include "myLexer.h"
#include "token.h"
#include <cstdlib>
#include "utilities.h"
#include <string>
#include <vector>
#include "../error/errorHandle.h"
#include "myLexer.h"
#include <stdexcept>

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
    return lines + 1;
}

bool myLexer::noLexicalError()
{
    return not(le.lexicalError);
}
void myLexer::thisIsAnLexicalError(const std::string &msg)
{
    le.lexicalError = true;
    le.message = std::string("Error : ") + msg;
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
            try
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
            }
            catch (const std::runtime_error &e)
            {
                // handle  error
                thisIsAnLexicalError(e.what());
            }
        }
        else if (isSingleQuote(c))
        {
            try
            {
                char output = getCharValue(s, currentPointer, endPointer);
                TOKEN tokenType = TOKEN::CHAR;
                Token t = Token(tokenType, output, getLineNo());
                addToken(t);
            }
            catch (const std::exception &e)
            {
                thisIsAnLexicalError(e.what());
            }
        }
        else if (isDoubleQuote(c))
        {
            try
            {
                std::string output = getStringValue(s, currentPointer, endPointer);
                TOKEN tokenType = TOKEN::STRING;
                Token t = Token(tokenType, output, getLineNo());
                addToken(t);
            }
            catch (const std::exception &e)
            {
                thisIsAnLexicalError(e.what());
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
            thisIsAnLexicalError("no tokens Matched \"" + std::string(1, c) + "\"");
        }
    }

    handleLexicalErrorIfAny();
}
