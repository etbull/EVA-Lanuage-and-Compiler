#include "../include/parser.h"

void Parser::parse(std::vector<Token>){

}

// For debugging purposes and testing!
int main(){
    std::string path {"/home/ethan-turnbull/projects/EVA-Lanuage-and-Compiler/sample_programs/addition.eva"};
    Lexer lexer;
    std::vector<Token> lexer_output {lexer.lex(path)};
    
    return 0;
}