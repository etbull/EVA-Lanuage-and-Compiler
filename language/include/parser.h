#pragma once

/*

Context Free Grammer

<Program> = <Statement List>
<Statement List> = <Statement> | <Statement> + <Statement List>
<Statement> = <Expression> 
            | <Expression> + <Expression>
            | <Expression> - <Expression>
            | <Expression> * <Expression>
            | <Expression> / <Expression>
            | "print" "(" <Expression> ")"
            | <Expression> "==" <Expression>
<Expression> = number | Idenftifier | 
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