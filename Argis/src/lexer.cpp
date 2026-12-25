#include <iostream>
#include <vector>
#include <string>
#include <variant>
#include <ctype.h>
#include <unordered_map>
#include "lexer.h"

inline const std::unordered_map<std::string_view, TokenType> tokenMap = {
    {"int",    TokenType::INTEGER},
    {"float",      TokenType::FLOAT},
    {"string",     TokenType::STRING},
    {"char",  TokenType::CHARACTER},

    {"if",         TokenType::IF},
    {"else",       TokenType::ELSE},
    {"print",      TokenType::PRINT},

    {"=",          TokenType::ASSIGN},
    {"==",         TokenType::EQ},
    {"+",          TokenType::PLUS},
    {"-",          TokenType::MINUS},
    {"*",          TokenType::MUL},
    {"/",          TokenType::DIV},
    {"(",          TokenType::LPAREN},
    {")",          TokenType::RPAREN},
    {"{",          TokenType::LBRACE},
    {"}",          TokenType::RBRACE},
    {";",          TokenType::SEMICOLON}
};

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::INTEGER: return "INTEGER";
        case TokenType::INTEGER_VALUE: return "INTEGER_VALUE";
        case TokenType::FLOAT: return "FLOAT";
        case TokenType::FLOAT_VALUE: return "FLOAT_VALUE";
        case TokenType::STRING: return "STRING";
        case TokenType::STRING_VALUE: return "STRING_VALUE";
        case TokenType::CHARACTER: return "CHARACTER";
        case TokenType::CHARACTER_VALUE: return "CHARACTER_VALUE";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::IF: return "IF";
        case TokenType::ELSE: return "ELSE";
        case TokenType::PRINT: return "PRINT";
        case TokenType::ASSIGN: return "ASSIGN";
        case TokenType::EQ: return "EQ";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::MUL: return "MUL";
        case TokenType::DIV: return "DIV";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::LBRACE: return "LBRACE";
        case TokenType::RBRACE: return "RBRACE";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::EOF_TOKEN: return "EOF";
        case TokenType::UNKNOWN: return "UNKNOWN";
    }
    return "UNKNOWN";
}

TokenValue operator+(const TokenValue& a, const TokenValue& b) {
    return std::visit(overloaded{
        [](int x, int y)                               { return TokenValue{x + y}; },
        [](float x, float y)                         { return TokenValue{x + y}; },
        [](const std::string& x, const std::string& y) { return TokenValue{x + y}; },
        [](const auto&, const auto&) -> TokenValue {
            throw std::domain_error("Invalid operand types for operator+");
        }
    }, a, b);
}

TokenValue operator-(const TokenValue& a, const TokenValue& b) {
    return std::visit(overloaded{
        [](int x, int y)       { return TokenValue{x - y}; },
        [](float x, float y) { return TokenValue{x - y}; },
        [](const auto&, const auto&) -> TokenValue {
            throw std::domain_error("Invalid operand types for operator-");
        }
    }, a, b);
}

TokenValue operator*(const TokenValue& a, const TokenValue& b) {
    return std::visit(overloaded{
        [](int x, int y)       { return TokenValue{x * y}; },
        [](float x, float y) { return TokenValue{x * y}; },
        [](const auto&, const auto&) -> TokenValue {
            throw std::domain_error("Invalid operand types for operator*");
        }
    }, a, b);
}

TokenValue operator/(const TokenValue& a, const TokenValue& b) {
    return std::visit(overloaded{
        [](int x, int y) -> TokenValue {
            if (y == 0) throw std::domain_error("Division by zero");
            return x / y;
        },
        [](float x, float y) -> TokenValue {
            if (y == 0.0) throw std::domain_error("Division by zero");
            return x / y;
        },
        [](const auto&, const auto&) -> TokenValue {
            throw std::domain_error("Invalid operand types for operator/");
        }
    }, a, b);
}

TokenValue powTV(TokenValue &a, TokenValue &b){
    return std::visit(overloaded{
        [](int x, int y) -> TokenValue { return static_cast<float>(std::pow(x, y)); },
        [](float x, float y) -> TokenValue { return std::pow(x, y); },
        [](const auto&, const auto&) -> TokenValue {
            throw std::domain_error("Invalid operand types for operator^");
        }
    }, a, b);
}



TokenType stringToTokenType(const std::string &str) {
    auto it = tokenMap.find(str);
    if(it != tokenMap.end()){
        return it->second;
    }
    return TokenType::UNKNOWN;
}


Token::Token(TokenType a, const std::string b, TokenValue c, size_t d, size_t e) : type(a), src(b), literal(c), row(d), col(e) {};


Lexer::Lexer() : line(""), row(0), col(0){

}

void Lexer::changeLine(const std::string &src){
    line = src;
    row++;
    col = 0;
}

char Lexer::CURR(std::string_view s){
    return s[col];
}

char Lexer::NEXT(std::string_view s){
    if(col+1 >= s.length()) return s[s.length()-1];
    return s[col+1];
}

std::string Lexer::getName(std::string_view s){
    std::string buf;
    buf.push_back(s[col++]);
    while(col < s.length()){
        if(!isalnum(s[col]) && s[col] != '_') break;
        buf.push_back(s[col++]);
    }
    return buf;
}

std::string Lexer::getNumber(std::string_view s){
    std::string buf;
    buf.push_back(s[col++]);
    bool alrdy = false;
    while(col < s.length()){
        if(!isdigit(s[col]) && s[col] != '.') break;
        if(s[col] == '.'){
            if(!alrdy) alrdy = true;
            else{
                std::cerr << "\nIncorrect Value Represenation.";
                col++;
                return "";
            }
        }
        buf.push_back(s[col++]);
    }
    return buf;
}


Token Lexer::getOp(char c){
    switch(c){
        case '+':
            return {TokenType::PLUS, "+", std::monostate{}, row, col};
        case '-':
            return {TokenType::MINUS, "-", std::monostate{}, row, col};
        case '*':
            return {TokenType::MUL, "*", std::monostate{}, row, col};
        case '/':
            return {TokenType::DIV, "/", std::monostate{}, row, col};
        case '=':
            return {TokenType::ASSIGN, "=", std::monostate{}, row, col};
        default:
            std::cerr << "\nOperator doesn't exist!";
            return {TokenType::EOF_TOKEN, "", std::monostate{}, row, col};
    }
}

std::vector<Token> Lexer::tokenize(){
    std::vector<Token> res{};
    size_t n = line.length();
    if(line.empty()) return res;
    while(col < n){
        while (col < n && isspace(static_cast<unsigned char>(line[col]))) {
            col++;
        }
        if (col >= n) break;
        char c = CURR(line);
        if (isalpha(c)) {
            size_t startCol = col;
            const std::string source = getName(line);
            TokenType type = stringToTokenType(source);
            if(type == TokenType::UNKNOWN){
                res.push_back({TokenType::IDENTIFIER, source, source, row, startCol});
            } else {
                res.push_back({type, source, std::monostate{}, row, startCol});
            }
        }
        else if(c == '+' || c == '-' || c == '*' || c == '/' || c == '='){
            Token t = getOp(c);
            res.push_back(t);
            col++;
        }
        else if(isdigit(c)){
            std::string numb = getNumber(line);
            if(numb.empty()){
                std::cerr << "\nIncorrect Value Represenation.";
                numb = "0";
            }
            size_t startCol = col;
            if(numb.find('.') != std::string::npos){
                res.push_back({TokenType::FLOAT_VALUE, numb, std::stof(numb), row, startCol});
            } else {
                res.push_back({TokenType::INTEGER_VALUE, numb, std::stoi(numb), row, startCol});
            }
            continue;
        }
        else{
            std::string_view sv(&c, 1);
            auto it = tokenMap.find(sv);
            if(it != tokenMap.end()){
                res.push_back({it->second, std::string(sv), std::monostate{}, row, col});
            }
            col++;
        }
    }
    return res;
}