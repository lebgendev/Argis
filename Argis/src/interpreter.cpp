#include "lexer.h"
#include "ast.h"
#include "interpreter.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <queue>



TokenStream::TokenStream() = default;
    
void TokenStream::append(std::vector<Token> &s){
    stream.insert(stream.end(),
        std::make_move_iterator(s.begin()),
        std::make_move_iterator(s.end()));
}

const Token& TokenStream::advance(){
    if(atLast()) return peek();
    return stream[pos++];
}

bool TokenStream::atLast(){
    return pos >= stream.size();
}

const Token& TokenStream::peek(size_t offset) {
    static const Token eof{TokenType::EOF_TOKEN, "", std::monostate{}, 0, 0};
    if (pos + offset >= stream.size()) return eof;
    return stream[pos + offset];
}








    ExpressionEvaluator::ExpressionEvaluator() = default;

    TokenValue ExpressionEvaluator::applyOperation(TokenValue a, TokenValue b, char op) {
        if (op == '+') return a + b;
        if (op == '-') return a - b;
        if (op == '*') return a * b;
        
        if (op == '/') {
            return a / b;
        }
        
        if (op == '^') return powTV(a, b);
        return 0;
    }

    int ExpressionEvaluator::precedence(const char &op){
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        if (op == '^') return 3;
        return 0;
    }

    bool ExpressionEvaluator::isRightAssociative(const char &op) {
        return (op == '^');
    }

    TokenValue ExpressionEvaluator::evaluate(const std::vector<Token> &stream, AST &pool){
        if(stream.empty()){
            throw std::runtime_error("No expression provided.");
        }
        std::stack<TokenValue> values;     
        std::stack<char> ops;     
    
        int n = stream.size();
        for (int i = 0; i < n; i++) {
            Token token = stream[i];

            if (token.type == TokenType::INTEGER_VALUE || token.type == TokenType::FLOAT_VALUE) {
                values.push(token.literal);
            }

            else if(token.type == TokenType::IDENTIFIER){
                values.push(pool.findAndRetrieve(token.src));
            }
        
            else {
                while (!ops.empty() && 
                    ((precedence(ops.top()) > precedence(token.src[0])) ||
                    (precedence(ops.top()) == precedence(token.src[0]) &&
                                        !isRightAssociative(token.src[0])))) {
                    
                    TokenValue val2 = values.top(); values.pop();
                    TokenValue val1 = values.top(); values.pop();
                    
                    char op = ops.top(); ops.pop();
                    
                    values.push(applyOperation(val1, val2, op));
                }
                ops.push(token.src[0]);
            }
        }

        while (!ops.empty()) {
            if(values.empty()){
                throw std::runtime_error("Incomplete operation.");
            }
            TokenValue val2 = values.top(); values.pop();
            if(values.empty()){
                throw std::runtime_error("Incomplete operation.");
            }
            TokenValue val1 = values.top(); values.pop();
        
            char op = ops.top(); ops.pop();
            values.push(applyOperation(val1, val2, op));
        }

        if(values.empty()){
            throw std::runtime_error("Incomplete expression.");
        }
        return values.top();
    }




    Interpreter::Interpreter(std::string_view filename) : stream(std::filesystem::path(filename)) {
        if (!stream.is_open()) {
            throw std::runtime_error("Could not open file: " + std::string(filename));
        }
        if(std::filesystem::path(filename).has_extension()){
            std::string ext = std::filesystem::path(filename).extension().string();
            if(ext == ".arg"){
                return;
            } 
        }
        throw std::runtime_error(std::string(filename) + " is not an .arg file!");
    }

    Interpreter::~Interpreter(){
        if(stream.is_open()) stream.close();
    }

    void Interpreter::interpret(){
        if(!stream.is_open()) return;

        TokenStream TS;

        std::string buffer;
        while(std::getline(stream, buffer)){
            lexer.changeLine(buffer);
            std::vector<Token> tokenBuffer = lexer.tokenize();
            TS.append(tokenBuffer);
        }

        while(!TS.atLast()){
            executeStream(TS);
        }
    }

    void Interpreter::executeStream(TokenStream &stream){
        if(stream.atLast()) return;

        const TokenType t = stream.peek().type;


        if (t == TokenType::INTEGER || t == TokenType::FLOAT ||
            t == TokenType::STRING  || t == TokenType::CHARACTER) {
            execDeclaration(stream);
            return;
        }

        switch (t) {
            case TokenType::PRINT:
                execPrint(stream);
                break;
            // case TokenType::IF:
            //     execIf(stream);
            //     break;
            // case TokenType::LBRACE:
            //     execBlock(stream);
            //     break;
            // case TokenType::IDENTIFIER:
            //     execAssignment(stream);
            //     break;
            case TokenType::SEMICOLON:
                stream.advance(); 
                break;
            default:
                throw std::runtime_error("Unexpected token: " + tokenTypeToString(t));
        }

        stream.advance();
    }

    const Token& Interpreter::expect(TokenStream &stream, TokenType expectation, const std::string &errorMessage){
        const Token &tok = stream.peek();
        const TokenType t = tok.type;
        if(t != expectation){
            throw std::runtime_error("(" + std::to_string(tok.row) + ", " + std::to_string(tok.col) + ") --> " + errorMessage);
        }
        return stream.advance();
    }

    void Interpreter::execDeclaration(TokenStream &stream){
        Token typeTok = stream.advance();
        Token nameTok = expect(stream, TokenType::IDENTIFIER, "Expected indentitifer.");
        expect(stream, TokenType::ASSIGN, "Expected = in declaration/assignment");

        // Implement value evaluation
        std::vector<Token> expression;
        while(!stream.atLast() && stream.peek().type != TokenType::SEMICOLON && stream.peek().type != TokenType::EOF_TOKEN){
            expression.push_back(stream.advance());
        }

        TokenValue val = ExpressionEvaluator::evaluate(expression, ASTree);

        expect(stream, TokenType::SEMICOLON, "Expected ;");

        if (!ASTree.createVar(nameTok.src, val)) { 
            throw std::runtime_error("Variable already exists: " + nameTok.src);
        }

    }

    void Interpreter::execPrint(TokenStream &stream){
        stream.advance();
        Token t = stream.advance();
        switch(t.type){
            case TokenType::IDENTIFIER:
                std::cout << ASTree.findAndRetrieve(t.src) << std::endl;
                break;
            case TokenType::FLOAT_VALUE:
            case TokenType::INTEGER_VALUE:
            case TokenType::STRING_VALUE:
            case TokenType::CHARACTER_VALUE:
                std::cout << t.literal << std::endl;
                break;
        }
    }

    



    