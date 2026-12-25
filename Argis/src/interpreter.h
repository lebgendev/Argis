#pragma once

#include "ast.h"
#include "lexer.h"
#include <fstream>
#include <string>
#include <cmath>
#include <stack>



class TokenStream{
    size_t pos = 0;
    std::vector<Token> stream{};
    public:
    TokenStream();
    void append(std::vector<Token> &s);
    const Token& peek(size_t offset = 0);
    bool atLast();
    const Token& advance();
};

class ExpressionEvaluator{
    ExpressionEvaluator();
    static TokenValue applyOperation(TokenValue a, TokenValue b, char op);

    static int precedence(const char &op);

    static bool isRightAssociative(const char &op);
public:
    static TokenValue evaluate(const std::vector<Token> &stream, AST &pool);
};





class Interpreter{
    AST ASTree;
    Lexer lexer;
    std::ifstream stream;
    bool status = true;
    public:
    Interpreter(std::string_view filename);

    ~Interpreter();

    void interpret();
    void executeStream(TokenStream &stream);
    const Token& expect(TokenStream &stream, TokenType expectation, const std::string &errorMessage);
    void execDeclaration(TokenStream &stream);
    void execPrint(TokenStream &stream);
};

