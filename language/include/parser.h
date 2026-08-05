#pragma once

/*

Context Free Grammer
E = E + T | E - T | E * T | E / T | T
T = num

*/

#include <iostream>
#include <vector>
#include "../include/token.h"
#include "../include/binTree.h"

#include "../include/lexer.h" // FOR DEBUGGING - REMOVE LATER


class Parser{
    public:
        void parse(std::vector<Token>);
    
    private:
        std::vector<binTree> tree_;
        std::vector<Token> lexer_output_;
        int current_index_ {0};
        Token look_forward(int amount);
        void ingest_token();
        void get_expression();
        void assignment();

};