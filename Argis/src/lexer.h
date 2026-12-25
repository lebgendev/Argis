#pragma once

#include <iostream>
#include <vector>
#include <variant>
#include <string>
#include <stdexcept>
#include <cmath>

using TokenValue = std::variant<int, float, std::string, char, std::monostate>;

template<class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };

template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;




TokenValue operator+(const TokenValue& a, const TokenValue& b);

TokenValue operator-(const TokenValue& a, const TokenValue& b);

TokenValue operator*(const TokenValue& a, const TokenValue& b);

TokenValue operator/(const TokenValue& a, const TokenValue& b);

TokenValue powTV(TokenValue &a, TokenValue &b);


inline std::ostream& operator<<(std::ostream& os, const TokenValue& val) {
    std::visit([&os](const auto& v) {
        using T = std::decay_t<decltype(v)>;
        if constexpr (std::is_same_v<T, std::monostate>) {
            os << "<none>";
        } else {
            os << v;
        }
    }, val);
    return os;
}



enum class TokenType {
    INTEGER,
    FLOAT,
    STRING,
    CHARACTER,
    IDENTIFIER,
    INTEGER_VALUE,
    FLOAT_VALUE,
    STRING_VALUE,
    CHARACTER_VALUE,

    IF,
    ELSE,
    PRINT,
    
    ASSIGN,
    EQ,
    PLUS,
    MINUS,
    MUL,
    DIV,
    
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    SEMICOLON,
    
    EOF_TOKEN,
    UNKNOWN
};

std::string tokenTypeToString(TokenType type);

struct Token{
    TokenType type = TokenType::UNKNOWN;
    std::string src = "";
    TokenValue literal = std::monostate{};
    size_t row;
    size_t col;
    Token(TokenType a, const std::string b, TokenValue c, size_t d, size_t e);
};

class Lexer{
    std::string line;
    size_t row;
    size_t col;
    public:
    explicit Lexer();

    void changeLine(const std::string &src);

    char CURR(std::string_view s);
    
    char NEXT(std::string_view s);

    std::string getName(std::string_view s);

    std::string getNumber(std::string_view s);


    Token getOp(char c);

    std::vector<Token> tokenize();
};