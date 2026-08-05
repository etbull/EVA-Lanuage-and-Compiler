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
        std::vector<Token> lexer_output;
        void look_forward(int);
        void ingest_token(int);
        void get_expression();

};