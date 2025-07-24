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

std::string myParser::errorMsgBuilder(std::string msg)
{
    return msg + " at line : " + std::to_string(current->line);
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

Statement myParser::parseAssignmentStmt()
{
    /*
       this parses reassignmnet of already declared varibale ex :
       a= expression;
       b;
    */
    Statement st;
    try
    {
        isNotTheEnd();

        // shd be an identifier
        Token idToken = *current;
        consumeToken({TOKEN::IDENTIFIER}, errorMsgBuilder("Expected identifier"));

        Identifier id;
        id.value = std::get<std::string>(idToken.value);

        isNotTheEnd();

        Assignment asgn;
        asgn.left = id;
        asgn.line = idToken.line;

        if (current->type == TOKEN::ASSIGNMENT)
        {
            consume();
            asgn.right = parseExpression({TOKEN::SEMICOLON});
        }
        consumeToken({TOKEN::SEMICOLON}, errorMsgBuilder("Expected ';' after assignment"));
        st.node = std::move(asgn);
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error(e.what());
    }
    return st;
}

Statement myParser::parseVariableDeclarationStmt()
{
    /*
       this parses like ex :
       int64 a;
       bool z = true;
   */
    Statement st;
    try
    {
        isNotTheEnd();

        // shd be a valid type token
        Token typeToken = *current;
        consumeToken({TOKEN::INT64, TOKEN::DOUBLE64, TOKEN::CHAR, TOKEN::STRING, TOKEN::BOOL}, errorMsgBuilder("Expected Valid VariableType"));
        ValueType vt = getValueType(typeToken);

        isNotTheEnd();

        // shd be a valid identifier
        Token idToken = *current;
        consumeToken({TOKEN::IDENTIFIER}, errorMsgBuilder("Expected identifier"));
        Identifier id;
        id.value = std::get<std::string>(idToken.value);

        isNotTheEnd();

        VariableDeclaration vd;
        vd.typeName = vt;
        vd.name = id;
        vd.line = idToken.line;

        if (current->type == TOKEN::ASSIGNMENT)
        {
            consume();
            vd.initializer = parseExpression({TOKEN::SEMICOLON});
        }

        consumeToken({TOKEN::SEMICOLON}, errorMsgBuilder("Expected ';' after variable declaration"));

        st.node = std::move(vd);
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error(e.what());
    }
    return st;
}

Statement myParser::parsePrintStmt()
{
    /*
      this parses print(expression);
    */
    Statement st;
    try
    {
        isNotTheEnd();
        Token printToken = *current;
        consumeToken({TOKEN::PRINT}, errorMsgBuilder("Expected print"));
        consumeToken({TOKEN::PARENTHESIS_LEFT}, errorMsgBuilder("Expected '(' after print"));
        PrintStatement ps;
        ps.line = printToken.line;
        ps.expression = parseExpression({TOKEN::PARENTHESIS_RIGHT});
        consumeToken({TOKEN::PARENTHESIS_RIGHT}, errorMsgBuilder("Expected ')' for print"));
        consumeToken({TOKEN::SEMICOLON}, errorMsgBuilder("Expected ';' after variable declaration"));
        st.node = std::move(ps);
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error(e.what());
    }
    return st;
}

Statement myParser::parseSingleStatement()
{
    try
    {
        Token currentToken = *current;
        preetyPrintSingleToken(currentToken);

        if (isSameType(currentToken.type, {TOKEN::INT64, TOKEN::DOUBLE64, TOKEN::CHAR, TOKEN::STRING, TOKEN::BOOL}))
        {
            return parseVariableDeclarationStmt();
        }
        else if (isSameType(currentToken.type, {TOKEN::IDENTIFIER}))
        {
            return parseAssignmentStmt();
        }
        else if (isSameType(currentToken.type, {TOKEN::PRINT}))
        {
            return parsePrintStmt();
        }
        else if (isSameType(currentToken.type, {TOKEN::IF}))
        {
            return parseIfStatement();
        }
        else if (isSameType(currentToken.type, {TOKEN::ELIF, TOKEN::ELSE}))
        {
            preetyPrintSingleToken(currentToken);
            throw std::runtime_error(errorMsgBuilder("Syntax Error") + "\r\n'" + tokenToString(currentToken.type) + "' without preceding 'IF'");
        }
        else
        {
            preetyPrintSingleToken(currentToken);
            throw std::runtime_error(errorMsgBuilder("Unexpected token") + "  value : " + tokenValueToString(currentToken.value));
        }
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error(e.what());
    }
}

Statements myParser::parseBody(std::initializer_list<TOKEN> stopTokens)
{
    /**
     *  Allowed statements
     *   variable declarations
     *   assignment
     *   condtional statemnts
     *   print / also function calls
     */
    Statements body;
    while (!isStopToken(stopTokens))
    {
        body.statements.push_back(std::move(parseSingleStatement()));
    }
    return body;
}

Statement myParser::parseIfStatement()
{
    /*
        this parses if(expression){} *elif(expression){}  ?else{}
    */
    Statement st;
    try
    {
        isNotTheEnd();
        Token ifToken = *current;
        consumeToken({TOKEN::IF}, errorMsgBuilder("Expected 'if'"));
        consumeToken({TOKEN::PARENTHESIS_LEFT}, errorMsgBuilder("Expected '(' after 'if'"));
        ConditionalStatements cStmts;
        cStmts.ifScope.line = ifToken.line;

        // important => dont allow condition if statements
        if (current->type == TOKEN::PARENTHESIS_RIGHT)
        {
            throw std::runtime_error(errorMsgBuilder("expected primary-expression before ')' token"));
        }

        cStmts.ifScope.expression = parseExpression({TOKEN::PARENTHESIS_RIGHT});
        consumeToken({TOKEN::PARENTHESIS_RIGHT}, errorMsgBuilder("Expected ')' after if condition"));
        consumeToken({TOKEN::CURLY_LEFT}, errorMsgBuilder("Expected '{' to start if body"));
        cStmts.ifScope.body = parseBody({TOKEN::CURLY_RIGHT});
        consumeToken({TOKEN::CURLY_RIGHT}, errorMsgBuilder("Expected '}' after if body"));

        while (isSameType(current->type, {TOKEN::ELIF}))
        {
            Token elifToken = *current;
            consumeToken({TOKEN::ELIF}, errorMsgBuilder("Expected 'elif'"));
            consumeToken({TOKEN::PARENTHESIS_LEFT}, errorMsgBuilder("Expected '(' after 'elif'"));
            ConditionalStatements::ElifScope elifScope;
            elifScope.line = elifToken.line;

            // important => dont allow condition elif statements
            if (current->type == TOKEN::PARENTHESIS_RIGHT)
            {
                throw std::runtime_error(errorMsgBuilder("expected primary-expression before ')' token"));
            }
            elifScope.expression = parseExpression({TOKEN::PARENTHESIS_RIGHT});
            consumeToken({TOKEN::PARENTHESIS_RIGHT}, errorMsgBuilder("Expected ')' after elif condition"));
            consumeToken({TOKEN::CURLY_LEFT}, errorMsgBuilder("Expected '{' after elif condition"));
            elifScope.body = parseBody({TOKEN::CURLY_RIGHT});
            consumeToken({TOKEN::CURLY_RIGHT}, errorMsgBuilder("Expected '}' after elif body"));
            cStmts.elifScope.push_back(std::move(elifScope));
        }
        if (isSameType(current->type, {TOKEN::ELSE}))
        {
            Token elseToken = *current;
            consumeToken({TOKEN::ELSE}, errorMsgBuilder("Expected 'else'"));
            consumeToken({TOKEN::CURLY_LEFT}, errorMsgBuilder("Expected '{' after 'else'"));
            ConditionalStatements::ElseScope elseScope;
            elseScope.line = elseToken.line;
            elseScope.body = parseBody({TOKEN::CURLY_RIGHT});
            consumeToken({TOKEN::CURLY_RIGHT}, errorMsgBuilder("Expected '}' after else body"));
            cStmts.elseScope.push_back(std::move(elseScope));
        }
        st.node = std::move(cStmts);
    }
    catch (const std::runtime_error &e)
    {
        throw std::runtime_error(e.what());
    }
    return st;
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
        Token t = *current;
        int64_t value = std::get<int64_t>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = Int64Literal{value};
        expression->line = t.line;
        return expression;
    }

    if (current->type == TOKEN::DOUBLE64)
    {
        Token t = *current;
        double value = std::get<double>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = Double64Literal{value};
        expression->line = t.line;
        return expression;
    }

    if (current->type == TOKEN::CHAR)
    {
        Token t = *current;
        char value = std::get<char>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = CharLiteral{value};
        expression->line = t.line;
        return expression;
    }

    if (current->type == TOKEN::TRUE || current->type == TOKEN::FALSE)
    {
        Token t = *current;
        bool value = std::get<bool>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = BoolLiteral{value};
        expression->line = t.line;
        return expression;
    }

    if (current->type == TOKEN::STRING)
    {
        Token t = *current;
        std::string value = std::get<std::string>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = StringLiteral{value};
        expression->line = t.line;
        return expression;
    }

    if (current->type == TOKEN::IDENTIFIER)
    {
        Token t = *current;
        std::string value = std::get<std::string>(current->value);
        consume();
        auto expression = std::make_unique<Expression>();
        expression->node = Identifier{value};
        expression->line = t.line;
        return expression;
    }

    throw std::runtime_error(errorMsgBuilder("Expected primary expression"));
}

void myParser::generateAst()
{ // allStatementsNode.statements.push_back(std::move(st));
    try
    {
        while (!isSameType(current->type, {TOKEN::_EOF}))
        {
            allStatementsNode.statements.push_back(std::move(parseSingleStatement()));
        }
    }
    catch (const std::runtime_error &e)
    {
        thisIsAnParsingError(e.what());
        handleParserErrorIfAny();
    }
}
