#include <iostream>
#include <vector>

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

struct Token{
    TokenType type = TokenType::EOF_TOKEN;
    const std::string src = "";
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
    explicit Lexer(std::string &src);

    char CURR(std::string_view s);
    
    char NEXT(std::string_view s);

    std::string getName(std::string_view s);

    std::string getNumber(std::string_view s);


    Token getOp(char c);

    std::vector<Token> tokenize();
};