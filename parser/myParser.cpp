#include <list>
#include "../lexer/token.h"
#include "../ast/ast.h"
#include "myParser.h"
#include <iostream>
#include <iterator>
#include <list>
#include <vector>
#include "utilities.h"
#include "utilities.h"
#include <utility>
#include "../preetyPrint/preetyPrint.h"

myParser::myParser(std::list<Token> &tokns)
{
    tokens = tokns;
    current = tokens.begin();
}

std::list<Token>::iterator myParser::consume()
{
    if (current == tokens.end())
    {
        throw std::runtime_error("Unexpected end of tokens");
    }
    ++current;
    return current;
}

bool myParser::isStopToken(std::initializer_list<TOKEN> stopTokens)
{
    for (TOKEN t : stopTokens)
    {
        if (current->type == t)
            return true;
    }
    return false;
}

void myParser::consumeToken(std::initializer_list<TOKEN> expectedTypes, const std::string &msg)
{
    if (current == tokens.end())
    {
        throw std::runtime_error("Unexpected end of tokens");
    }

    for (TOKEN t : expectedTypes)
    {
        if (current->type == t)
        {
            consume();
            return;
        }
    }

    throw std::runtime_error(msg);
}

void myParser::isNotTheEnd()
{
    if (current == tokens.end() || (current->type == TOKEN::_EOF))
    {
        throw std::runtime_error("Reached End during Parsing");
    }
}

void myParser::handleParserErrorIfAny()
{
    if (pe.parsingError)
    {
        pe.handleParsingError();
        std::exit(1);
    }
}

void myParser::thisIsAnParsingError(std::string msg)
{
    pe.parsingError = true;
    pe.message = msg;
}

void myParser::parseAssignmentStmt()
{
    /*
       this parses reassignmnet of already declared varibale ex :
       a= expression;
       b;
    */
    try
    {
        isNotTheEnd();

        // shd be an identifier
        Token idToken = *current;
        consumeToken({TOKEN::IDENTIFIER}, "Expected identifier at line : " + std::to_string(current->line));

        Identifier id;
        id.value = std::get<std::string>(idToken.value);

        isNotTheEnd();

        Assignment asgn;
        asgn.left = id;

        if (current->type == TOKEN::ASSIGNMENT)
        {
            consume();
            asgn.right = parseExpression({TOKEN::SEMICOLON});
        }
        Statement st;
        st.node = std::move(asgn);
        allStatementsNode.statements.push_back(std::move(st));
        consumeToken({TOKEN::SEMICOLON}, "Expected ';' after assignment at line : " + std::to_string(current->line));
    }
    catch (const std::runtime_error &e)
    {
        thisIsAnParsingError(e.what());
    }
}

void myParser::parseVariableDeclarationStmt()
{
    /*
       this parses like ex :
       int64 a;
       bool z = true;
   */
    try
    {
        isNotTheEnd();

        // shd be a valid type token
        Token typeToken = *current;
        consumeToken({TOKEN::INT64, TOKEN::DOUBLE64, TOKEN::CHAR, TOKEN::STRING, TOKEN::BOOL}, "Expected Valid VariableType at line : " + std::to_string(current->line));
        ValueType vt = getValueType(typeToken);

        isNotTheEnd();

        // shd be a valid identifier
        Token idToken = *current;
        consumeToken({TOKEN::IDENTIFIER}, "Expected identifier at line : " + std::to_string(current->line));
        Identifier id;
        id.value = std::get<std::string>(idToken.value);

        isNotTheEnd();

        VariableDeclaration vd;
        vd.typeName = vt;
        vd.name = id;

        if (current->type == TOKEN::ASSIGNMENT)
        {
            consume();
            vd.initializer = parseExpression({TOKEN::SEMICOLON});
        }

        consumeToken({TOKEN::SEMICOLON}, "Expected ';' after variable declaration at line : " + std::to_string(current->line));

        Statement st;
        st.node = std::move(vd);
        allStatementsNode.statements.push_back(std::move(st));
    }
    catch (const std::runtime_error &e)
    {
        thisIsAnParsingError(e.what());
    }
}

void myParser::parsePrintStmt()
{
    /*
      this parses print(expression);
    */
    try
    {
        isNotTheEnd();
        consumeToken({TOKEN::PRINT}, "Expected print at line : " + std::to_string(current->line));
        consumeToken({TOKEN::PARENTHESIS_LEFT}, "Expected '(' after print at line : " + std::to_string(current->line));
        PrintStatement ps;
        ps.expression = parseExpression({TOKEN::PARENTHESIS_RIGHT});
        consumeToken({TOKEN::PARENTHESIS_RIGHT}, "Expected ')' for print at line : " + std::to_string(current->line));
        consumeToken({TOKEN::SEMICOLON}, "Expected ';' after variable declaration at line : " + std::to_string(current->line));
        Statement st;
        st.node = std::move(ps);
        allStatementsNode.statements.push_back(std::move(st));
    }
    catch (const std::runtime_error &e)
    {
        thisIsAnParsingError(e.what());
    }
}
Statement myParser::parseSingleStatement()
{
}

Statements myParser::parseBody(std::initializer_list<TOKEN> stopTokens)
{
    Statements body;
    /**
     *  Allowed statements
     *   variable declarations
     *   assignment
     *   condtional statemnts
     *   print / also function calls
     */
    while (!isStopToken(stopTokens))
    {
        Token currentToken = *current;
        if (isSameType(currentToken.type, {TOKEN::INT64, TOKEN::DOUBLE64, TOKEN::CHAR, TOKEN::STRING, TOKEN::BOOL}))
        {
            parseVariableDeclarationStmt();
        }
    }

    return body;
}

void myParser::parseIfStatement()
{
    /*
        this parses if(expression){} *elif(expression){}  ?else{}
    */
    try
    {
        isNotTheEnd();
        consumeToken({TOKEN::IF}, "Expected If at line : " + std::to_string(current->line));
        consumeToken({TOKEN::PARENTHESIS_LEFT}, "Expected '(' after if at line : " + std::to_string(current->line));
        ConditionalStatements cStmts;
        cStmts.ifScope.expression = parseExpression({TOKEN::PARENTHESIS_RIGHT});
        consumeToken({TOKEN::PARENTHESIS_RIGHT}, "Expected ')' after if(expression at line : " + std::to_string(current->line));
        consumeToken({TOKEN::CURLY_LEFT}, "Expected '{' after if(expression) at line : " + std::to_string(current->line));
        cStmts.ifScope.body = parseBody({TOKEN::CURLY_RIGHT});
        consumeToken({TOKEN::CURLY_LEFT}, "Expected '}' after if(expression){ statements....  at line : " + std::to_string(current->line));

        // while(isSameType(*current,{TOKEN::ELIF}))
        // {

        // }
    }
    catch (const std::runtime_error &e)
    {
        thisIsAnParsingError(e.what());
    }
}

std::unique_ptr<Expression> myParser::parseExpression(std::initializer_list<TOKEN> stopTokens)
{

    /*
        The top most in operator precendence table goes to bottom
        parseExpression()
          |-> parseOrExpression()
                ||   (logical OR)
                |-> parseAndExpression()
                      &&   (logical AND)
                      |-> parseBitwiseOrExpression()
                            |   (bitwise OR)
                            |-> parseBitwiseXorExpression()
                                  ^   (bitwise XOR)
                                  |-> parseBitwiseAndExpression()
                                        &   (bitwise AND)
                                        |-> parseEqualityExpression()
                                              ==, !=
                                              |-> parseRelationalExpression()
                                                    <, <=, >, >=
                                                    |-> parseAdditiveExpression()
                                                          +, -
                                                          |-> parseMultiplicativeExpression()
                                                                *,/,%
                                                                |-> parseUnaryExpression()
                                                                      !, ~, - (negate),+
                                                                      |-> parsePrimaryExpression()
                                                                            literals, identifiers, ( )
    */

    return parseOrExpression(stopTokens);
}

std::unique_ptr<Expression> myParser::parseOrExpression(std::initializer_list<TOKEN> stopTokens)
{
    // ||
    if (isStopToken(stopTokens))
        return nullptr;
    auto left = parseAndExpression(stopTokens);
    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::OR)
        {
            op = BinaryOpeartorType::OR;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseAndExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }

    return left;
}

std::unique_ptr<Expression> myParser::parseAndExpression(std::initializer_list<TOKEN> stopTokens)
{
    // &&
    if (isStopToken(stopTokens))
        return nullptr;
    auto left = parseBitwiseOrExpression(stopTokens);

    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::AND)
        {
            op = BinaryOpeartorType::AND;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseBitwiseOrExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }
    return left;
}

std::unique_ptr<Expression> myParser::parseBitwiseOrExpression(std::initializer_list<TOKEN> stopTokens)
{
    //  |
    if (isStopToken(stopTokens))
        return nullptr;
    auto left = parseBitwiseAndExpression(stopTokens);
    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::BOR)
        {
            op = BinaryOpeartorType::BOR;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseBitwiseAndExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }
    return left;
}

std::unique_ptr<Expression> myParser::parseBitwiseAndExpression(std::initializer_list<TOKEN> stopTokens)
{
    // &
    if (isStopToken(stopTokens))
        return nullptr;

    auto left = parseEqualityExpression(stopTokens);
    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::BAND)
        {
            op = BinaryOpeartorType::BAND;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseEqualityExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }
    return left;
}

std::unique_ptr<Expression> myParser::parseEqualityExpression(std::initializer_list<TOKEN> stopTokens)
{
    // == and !=
    if (isStopToken(stopTokens))
        return nullptr;

    auto left = parseRelationalExpression(stopTokens);
    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::EQUAL)
        {
            op = BinaryOpeartorType::EQUAL;
        }
        else if (current->type == TOKEN::NOT_EQUAL)
        {
            op = BinaryOpeartorType::NOT_EQUAL;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseRelationalExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }
    return left;
}

std::unique_ptr<Expression> myParser::parseRelationalExpression(std::initializer_list<TOKEN> stopTokens)
{
    // > and >= and < and <=
    if (isStopToken(stopTokens))
        return nullptr;

    auto left = parseAdditiveExpression(stopTokens);
    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::GREATER_THAN)
        {
            op = BinaryOpeartorType::GREATER_THAN;
        }
        else if (current->type == TOKEN::GREATER_THAN_EQUAL)
        {
            op = BinaryOpeartorType::GREATER_THAN_EQUAL;
        }
        else if (current->type == TOKEN::LESS_THAN)
        {
            op = BinaryOpeartorType::LESS_THAN;
        }
        else if (current->type == TOKEN::LESS_THAN_EQUAL)
        {
            op = BinaryOpeartorType::LESS_THAN_EQUAL;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseAdditiveExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }
    return left;
}

std::unique_ptr<Expression> myParser::parseAdditiveExpression(std::initializer_list<TOKEN> stopTokens)
{
    // + and -
    if (isStopToken(stopTokens))
        return nullptr;

    auto left = parseMultiplicativeExpression(stopTokens);
    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::PLUS)
        {
            op = BinaryOpeartorType::PLUS;
        }
        else if (current->type == TOKEN::MINUS)
        {
            op = BinaryOpeartorType::MINUS;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseMultiplicativeExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }
    return left;
}

std::unique_ptr<Expression> myParser::parseMultiplicativeExpression(std::initializer_list<TOKEN> stopTokens)
{
    // * and / and %
    isNotTheEnd();
    if (isStopToken(stopTokens))
    {
        return nullptr;
    }
    auto left = parseUnaryExpression(stopTokens);

    while (true)
    {
        isNotTheEnd();
        if (isStopToken(stopTokens))
            break;
        BinaryOpeartorType op;
        if (current->type == TOKEN::MULTIPLY)
        {
            op = BinaryOpeartorType::MULTIPLY;
        }
        else if (current->type == TOKEN::DIVIDE)
        {
            op = BinaryOpeartorType::DIVIDE;
        }
        else if (current->type == TOKEN::MODULO)
        {
            op = BinaryOpeartorType::MODULO;
        }
        else
        {
            break;
        }
        consume();
        auto right = parseUnaryExpression(stopTokens);
        auto newLeft = std::make_unique<Expression>();
        BinaryExpression be;
        be.op = op;
        be.left = std::move(left);
        be.right = std::move(right);
        newLeft->node = std::move(be);
        left = std::move(newLeft);
    }
    return left;
}

std::unique_ptr<Expression> myParser::parseUnaryExpression(std::initializer_list<TOKEN> stopTokens)
{
    // ! and ~ and + and -
    isNotTheEnd();
    if (isStopToken(stopTokens))
    {
        return nullptr;
    }

    if (current->type == TOKEN::NOT)
    {
        consume();
        UnaryExpression ue;
        ue.op = UnaryOperatorType::NOT;
        ue.expr = parseUnaryExpression(stopTokens);
        auto expression = std::make_unique<Expression>();
        expression->node = std::move(ue);
        return expression;
    }

    if (current->type == TOKEN::BNOT)
    {
        consume();
        UnaryExpression ue;
        ue.op = UnaryOperatorType::BNOT;
        ue.expr = parseUnaryExpression(stopTokens);
        auto expression = std::make_unique<Expression>();
        expression->node = std::move(ue);
        return expression;
    }
    if (current->type == TOKEN::PLUS)
    {
        consume();
        UnaryExpression ue;
        ue.op = UnaryOperatorType::PLUS;
        ue.expr = parseUnaryExpression(stopTokens);
        auto expression = std::make_unique<Expression>();
        expression->node = std::move(ue);
        return expression;
    }
    if (current->type == TOKEN::MINUS)
    {
        consume();
        UnaryExpression ue;
        ue.op = UnaryOperatorType::MINUS;
        ue.expr = parseUnaryExpression(stopTokens);
        auto expression = std::make_unique<Expression>();
        expression->node = std::move(ue);
        return expression;
    }

    return parsePrimaryExpression(stopTokens);
}

std::unique_ptr<Expression> myParser::parsePrimaryExpression(std::initializer_list<TOKEN> stopTokens)
{
    // (expression)  and (values)
    isNotTheEnd();
    if (isStopToken(stopTokens))
    {
        return nullptr;
    }

    if (current->type == TOKEN::PARENTHESIS_LEFT)
    {
        consume();
        auto expression = parseExpression({TOKEN::PARENTHESIS_RIGHT});
        consumeToken({TOKEN::PARENTHESIS_RIGHT}, "Expected ')' after expression");
        return expression;
    }

    if (current->type == TOKEN::INT64)
    {
        int64_t value = std::get<int64_t>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = Int64Literal{value};
        return expression;
    }

    if (current->type == TOKEN::DOUBLE64)
    {
        double value = std::get<double>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = Double64Literal{value};
        return expression;
    }

    if (current->type == TOKEN::CHAR)
    {
        char value = std::get<char>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = CharLiteral{value};
        return expression;
    }

    if (current->type == TOKEN::TRUE || current->type == TOKEN::FALSE)
    {
        bool value = std::get<bool>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = BoolLiteral{value};
        return expression;
    }

    if (current->type == TOKEN::STRING)
    {
        std::string value = std::get<std::string>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = StringLiteral{value};
        return expression;
    }

    if (current->type == TOKEN::IDENTIFIER)
    {
        std::string value = std::get<std::string>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = Identifier{value};
        return expression;
    }

    throw std::runtime_error("Expected primary expression at line: " + std::to_string(current->line));
}

void myParser::generateAst()
{
    try
    {
        while (!isSameType(current->type, {TOKEN::_EOF}))
        {
            Token currentToken = *current;
            preetyPrintSingleToken(currentToken);

            if (isSameType(currentToken.type, {TOKEN::INT64, TOKEN::DOUBLE64, TOKEN::CHAR, TOKEN::STRING, TOKEN::BOOL}))
            {
                parseVariableDeclarationStmt();
            }
            else if (isSameType(currentToken.type, {TOKEN::IDENTIFIER}))
            {
                parseAssignmentStmt();
            }
            else if (isSameType(currentToken.type, {TOKEN::PRINT}))
            {
                parsePrintStmt();
            }
            else if (isSameType(currentToken.type, {TOKEN::IF}))
            {
            }
            else if (isSameType(currentToken.type, {TOKEN::ELIF, TOKEN::ELSE}))
            {
                preetyPrintSingleToken(currentToken);
                throw std::runtime_error("Syntax Error at line: " + std::to_string(currentToken.line) + "\r\n'" + tokenToString(currentToken.type) + "' without preceding 'if'");
            }
            else
            {
                preetyPrintSingleToken(currentToken);
                throw std::runtime_error("Unexpected token at line: " + std::to_string(currentToken.line) + "  value : " + tokenValueToString(currentToken.value));
            }
        }
    }
    catch (const std::runtime_error &e)
    {
        thisIsAnParsingError(e.what());
        handleParserErrorIfAny();
    }
}
