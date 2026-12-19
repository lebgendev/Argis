#include <variant>


using TokenValue = std::variant<int, float, std::string, char, std::monostate>;

class VarPool{
    std::unordered_map<std::string_view, TokenValue> map;
    std::stack<std::pair<std::string_view, int>> stk;
public:
    bool exists(std::string_view s);
    void freeScopeGarbage(int level);
    uint8_t createVar(std::string_view s, TokenValue v, int level);
};

class AST{
    VarPool pool;
    int level = -1;
public:
    void enterScope();
    void leaveScope();
    uint8_t createVar(std::string_view s, TokenValue v, int level);
};