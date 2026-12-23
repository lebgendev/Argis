#include <iostream>
#include <stack>
#include <variant>
#include <string>
#include <stack>
#include <unordered_map>
#include <utility>
#include <cstdint>
#include "ast.h"


VarPool::VarPool() = default;

bool VarPool::exists(std::string_view s){
    auto it = map.find(std::string(s));
    return it != map.end();
}
void VarPool::freeScopeGarbage(int level){
    while(!stk.empty() && stk.top().second == level){
        map.erase(stk.top().first);
        stk.pop();
    }
}
uint8_t VarPool::createVar(const std::string &s, TokenValue v, int level){
    if(exists(s)) return 0;
    stk.push({s, level});
    map[s] = v;
    return 1;
}


TokenValue VarPool::findAndRetrieve(const std::string &s){
    if(exists(s)) return map[s];
    throw std::runtime_error("Variable " + s + " does not exist.");
}

AST::AST() = default;

void AST::enterScope(){
    level++;
}
void AST::leaveScope(){
    pool.freeScopeGarbage(level);
    level--;
}
uint8_t AST::createVar(const std::string &s, TokenValue v){
    return pool.createVar(s, v, level);
} 

TokenValue AST::findAndRetrieve(const std::string &s){
    return pool.findAndRetrieve(s);
}

