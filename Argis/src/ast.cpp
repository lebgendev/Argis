#include <iostream>
#include <stack>
#include <variant>
#include <string>
#include <stack>
#include <unordered_map>
#include <utility>

using TokenValue = std::variant<int, float, std::string, char, std::monostate>;


class VarPool{
    std::unordered_map<std::string_view, TokenValue> map;
    std::stack<std::pair<std::string_view, int>> stk;
public:
    bool exists(std::string_view s){
        auto it = map.find(s);
        return it != map.end();
    }
    void freeScopeGarbage(int level){
        while(!stk.empty() && stk.top().second == level){
            map.erase(stk.top().first);
            stk.pop();
        }
    }
    bool createVar(std::string_view s, TokenValue v, int level){
        if(exists(s)) return false;
        stk.push({s, level});
        map[s] = v;
        return true;
    }
};

class AST{
    VarPool pool;
    int level = -1;
public:
    void enterScope(){
        level++;
    }
    void leaveScope(){
        pool.freeScopeGarbage(level);
        level--;
    }
    bool createVar(std::string_view s, TokenValue v, int level){
        return pool.createVar(s, v, level);
    } 
};

