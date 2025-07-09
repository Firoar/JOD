#include "myLexer.h"
#include "token.h"
#include <cstdlib>
#include "utilities.h"
#include <string>
#include <vector>
#include "../error/errorHandle.h"
#include "myLexer.h"
#include <stdexcept>
#include <iostream>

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
    tokens.push_back(Token(TOKEN::_EOF, "eof", getLineNo()));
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
            if (tokenType == TOKEN::TRUE)
            {
                Token t = Token(tokenType, true, getLineNo());
                addToken(t);
            }
            else if (tokenType == TOKEN::FALSE)
            {
                Token t = Token(tokenType, false, getLineNo());
                addToken(t);
            }
            else
            {
                Token t = Token(tokenType, word, getLineNo());
                addToken(t);
            }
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
        else
        {
            TOKEN tokenType = TOKEN::UNKNOWN;
            std::string val;
            switch (c)
            {
            case '*':
                tokenType = TOKEN::MULTIPLY;
                addToken(Token(tokenType, '*', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case '/':
                tokenType = TOKEN::DIVIDE;
                addToken(Token(tokenType, '/', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case '^':
                tokenType = TOKEN::XOR;
                addToken(Token(tokenType, '^', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case '(':
                tokenType = TOKEN::PARENTHESIS_LEFT;
                addToken(Token(tokenType, '(', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case ')':
                tokenType = TOKEN::PARENTHESIS_RIGHT;
                addToken(Token(tokenType, ')', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case '{':
                tokenType = TOKEN::CURLY_LEFT;
                addToken(Token(tokenType, '{', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case '}':
                tokenType = TOKEN::CURLY_RIGHT;
                addToken(Token(tokenType, '}', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case '~':
                tokenType = TOKEN::BNOT;
                addToken(Token(tokenType, '~', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case ';':
                tokenType = TOKEN::SEMICOLON;
                addToken(Token(tokenType, ';', getLineNo()));
                incrementPointer(currentPointer);
                break;
            case '+':
                val = "+";
                tokenType = TOKEN::PLUS;
                incrementPointer(currentPointer);
                addToken(Token(tokenType, val, getLineNo()));
                break;
            case '-':
                val = "-";
                tokenType = TOKEN::MINUS;
                incrementPointer(currentPointer);
                addToken(Token(tokenType, val, getLineNo()));
                break;
            case '=':
                val = "=";
                tokenType = TOKEN::ASSIGNMENT;
                incrementPointer(currentPointer);
                if (isNotAtEnd(currentPointer, endPointer))
                {
                    if (s[currentPointer] == '=')
                    {
                        tokenType = TOKEN::EQUAL;
                        val += '=';
                        incrementPointer(currentPointer);
                    }
                }
                addToken(Token(tokenType, val, getLineNo()));
                break;
            case '>':
                val = ">";
                tokenType = TOKEN::GREATER_THAN;
                incrementPointer(currentPointer);
                if (isNotAtEnd(currentPointer, endPointer))
                {
                    if (s[currentPointer] == '=')
                    {
                        tokenType = TOKEN::GREATER_THAN_EQUAL;
                        val += '=';
                        incrementPointer(currentPointer);
                    }
                }
                addToken(Token(tokenType, val, getLineNo()));
                break;
            case '<':
                val = "<";
                tokenType = TOKEN::LESS_THAN;
                incrementPointer(currentPointer);
                if (isNotAtEnd(currentPointer, endPointer))
                {
                    if (s[currentPointer] == '=')
                    {
                        tokenType = TOKEN::LESS_THAN_EQUAL;
                        val += '=';
                        incrementPointer(currentPointer);
                    }
                }
                addToken(Token(tokenType, val, getLineNo()));
                break;
            case '|':
                val = "|";
                tokenType = TOKEN::BOR;
                incrementPointer(currentPointer);
                if (isNotAtEnd(currentPointer, endPointer))
                {
                    if (s[currentPointer] == '|')
                    {
                        tokenType = TOKEN::OR;
                        val += '|';
                        incrementPointer(currentPointer);
                    }
                }
                addToken(Token(tokenType, val, getLineNo()));
                break;
            case '&':
                val = "&";
                tokenType = TOKEN::BAND;
                incrementPointer(currentPointer);
                if (isNotAtEnd(currentPointer, endPointer))
                {
                    if (s[currentPointer] == '&')
                    {
                        tokenType = TOKEN::AND;
                        val += '&';
                        incrementPointer(currentPointer);
                    }
                }
                addToken(Token(tokenType, val, getLineNo()));
                break;
            case '!':
                val = "!";
                tokenType = TOKEN::NOT;
                incrementPointer(currentPointer);
                if (isNotAtEnd(currentPointer, endPointer))
                {
                    if (s[currentPointer] == '=')
                    {
                        tokenType = TOKEN::NOT_EQUAL;
                        val += '=';
                        incrementPointer(currentPointer);
                    }
                }
                addToken(Token(tokenType, val, getLineNo()));
                break;
            default:
                break;
            }
            if (tokenType == TOKEN::UNKNOWN)
            {
                // handle error
                thisIsAnLexicalError("no tokens Matched \"" + std::string(1, c) + "\"");
            }
        }
    }

    handleLexicalErrorIfAny();
}
