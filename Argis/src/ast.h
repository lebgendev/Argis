#pragma once

#include <variant>
#include <unordered_map>
#include <stack>
#include <cstdint>

using TokenValue = std::variant<int, float, std::string, char, std::monostate>;

class VarPool{
    std::unordered_map<std::string, TokenValue> map;
    std::stack<std::pair<const std::string, int>> stk;
public:
    VarPool();
    bool exists(std::string_view s);
    void freeScopeGarbage(int level);
    uint8_t createVar(const std::string &s, TokenValue v, int level);
    TokenValue findAndRetrieve(const std::string &s);
};

class AST{
    VarPool pool;
    int level = -1;
public:
    AST();
    void enterScope();
    void leaveScope();
    uint8_t createVar(const std::string &s, TokenValue v);
    TokenValue findAndRetrieve(const std::string &s);
};