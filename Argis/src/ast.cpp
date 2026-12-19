#include <iostream>
#include <stack>
#include <variant>
#include <string>
#include <stack>
#include <unordered_map>
#include <utility>
#include <cstdint>
#include "ast.h"


bool VarPool::exists(std::string_view s){
    auto it = map.find(s);
    return it != map.end();
}
void VarPool::freeScopeGarbage(int level){
    while(!stk.empty() && stk.top().second == level){
        map.erase(stk.top().first);
        stk.pop();
    }
}
uint8_t VarPool::createVar(std::string_view s, TokenValue v, int level){
    if(exists(s)) return false;
    stk.push({s, level});
    map[s] = v;
    return true;
}


void AST::enterScope(){
    level++;
}
void AST::leaveScope(){
    pool.freeScopeGarbage(level);
    level--;
}
uint8_t AST::createVar(std::string_view s, TokenValue v, int level){
    return pool.createVar(s, v, level);
} 

