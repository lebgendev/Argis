#include <iostream>
#include <vector>
#include <string>
#include <variant>
#include <ctype.h>
#include <unordered_map>

using TokenValue = std::variant<int, float, std::string, char, std::monostate>;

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

inline const std::unordered_map<std::string, TokenType> tokenMap = {
    {"int",    TokenType::INTEGER},
    {"float",      TokenType::FLOAT},
    {"string",     TokenType::STRING},
    {"char",  TokenType::CHARACTER},
    {"IDENTIFIER", TokenType::IDENTIFIER},
    {"EOF_TOKEN",  TokenType::EOF_TOKEN},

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

TokenType stringToTokenType(const std::string &str) {
    auto it = tokenMap.find(str);
    if(it != tokenMap.end()){
        return it->second;
    }
    return TokenType::UNKNOWN;
}

struct Token{
    TokenType type = TokenType::EOF_TOKEN;
    const std::string src = "";
    TokenValue literal = std::monostate{};
    size_t row;
    size_t col;
    Token(TokenType a, const std::string b, TokenValue c, size_t d, size_t e) :
    type(a), src(b), literal(c), row(d), col(e) {};
};

class Lexer{
    std::string line;
    size_t row;
    size_t col;
    public:
    explicit Lexer(std::string &src) : line(src), row(0), col(0){

    }

    char CURR(std::string_view s){
        return s[col];
    }

    char NEXT(std::string_view s){
        return s[col+1];
    }

    std::string getName(std::string_view s){
        std::string buf;
        buf.push_back(s[col++]);
        while(col < s.length()){
            if(!isalnum(s[col]) && s[col] != '_') break;
            buf.push_back(s[col++]);
        }
        return buf;
    }

    std::string getNumber(std::string_view s){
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


    Token getOp(char c){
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

    std::vector<Token> tokenize(){
        std::vector<Token> res{};
        size_t n = line.length();
        while(col < n){
            char c = CURR(line);
            while (isspace(c)){
                col++;
                c = CURR(line);
                continue;
            }
            if (isalpha(c)) {
                const std::string source = getName(line);
                TokenType type = stringToTokenType(source);
                if(type == TokenType::UNKNOWN){
                    res.push_back({TokenType::IDENTIFIER, source, source, row, col});
                } else {
                    res.push_back({type, source, std::monostate{}, row, col});
                }
                continue;
            }
            if(c == '+' || c == '-' || c == '*' || c == '/' || c == '='){
                Token t = getOp(c);
                res.push_back(t);
                col++;
                continue;
            }
            if(isdigit(c)){
                std::cout << "inNumber";
                std::string numb = getNumber(line);
                if(numb.empty()){
                    std::cerr << "\nIncorrect Value Represenation.";
                    numb = "0";
                }
                if(numb.find('.') != std::string::npos){
                    res.push_back({TokenType::FLOAT_VALUE, numb, std::stof(numb), row, col});
                } else {
                    res.push_back({TokenType::INTEGER_VALUE, numb, std::stoi(numb), row, col});
                }
                continue;
            }
            if(c == ';'){
                res.push_back({TokenType::SEMICOLON, "", std::monostate{}, row, col});
                col++;
            }
        }
        return res;
    } 
};


int main(){
    std::string str = "int hello = 5..;";
    Lexer lex(str);
    std::vector<Token> r = lex.tokenize();
    for(Token n : r){
        std::cout << tokenTypeToString(n.type) << "\n";
    }
    return 0;
}