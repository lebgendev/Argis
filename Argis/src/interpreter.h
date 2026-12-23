#pragma once

#include "ast.h"
#include "lexer.h"
#include <fstream>
#include <string>
#include <queue>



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
