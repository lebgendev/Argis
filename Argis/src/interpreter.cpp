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
        const TokenType t = stream.peek().type;
        if(t != expectation){
            throw std::runtime_error(errorMessage);
        }
        return stream.advance();
    }

    void Interpreter::execDeclaration(TokenStream &stream){
        Token typeTok = stream.advance();
        Token nameTok = expect(stream, TokenType::IDENTIFIER, "Expected indentitifer.");
        expect(stream, TokenType::ASSIGN, "Expected = in declaration/assignment");


        TokenValue val = stream.advance().literal; 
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

    



    