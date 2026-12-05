#pragma once

/*

Context Free Grammer

P -> S P | epsilon
S -> I = E; | if ( E ) { P } else { p }
            | if ( E ) { P } 
            | while ( E ) { P } 
            | E
E -> C (('+' | '-') C)*
C -> T (('*' | '/') T)*
T -> I | N | '(' E ')'

*/

#include <memory>
#include "lexer.h"
#include "token.h"
#include <string>
#include <iostream>

class Parser {
private: 
        const std::unique_ptr<std::vector<Token>>& buffer;
        const std::unique_ptr<Lexer>& lexer_ptr;

public: 
        Parser();
        void paste(std::unique_ptr<Lexer> lexer);
        void getBuffer(const Lexer& lexer);
};

