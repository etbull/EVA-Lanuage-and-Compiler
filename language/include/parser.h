#pragma once

/*

Context Free Grammer

P -> S P | epsilon
S -> I = E; | if ( E ) { P } else { p }
            | if ( E ) { P } 
            | while ( E ) { P } 
            | E;
E -> C (('+' | '-') C)*
C -> T (('*' | '/') T)*
T -> I | N | '(' E ')'

*/

#include <iostream>
#include <vector>
#include "../include/token.h"
#include "../include/binTree.h"

#include "../include/lexer.h" // FOR DEBUGGING - REMOVE LATER


class Parser{
    public:
        void parse(std::vector<Token>& tokens);
    
    private:
        std::vector<binTree> tree_;
        std::vector<Token> lexer_output_;
        int current_index_ {0};
        Token look_forward(int amount);
        void ingest_token();
        void get_expression();
        void assignment();

};