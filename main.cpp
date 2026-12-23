#include <iostream>
#include "interpreter.h"


int main(int argc, char* argv[]){
    if(argc < 2){
        std::cerr << "\nNo file input provided.";
        return 1;
    }
    Interpreter argis(argv[1]);
    argis.interpret();

    return 0;
}