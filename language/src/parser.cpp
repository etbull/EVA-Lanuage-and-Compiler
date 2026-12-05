#include "../include/parser.h"

Parser::Parser(std::vector<Token> tokens) : buffer(std::move(tokens))
{}

// Main for testing and de-bugging

int main(){
    // Creating the lexer and getting tokens
    std::unique_ptr<Lexer> lexer = std::make_unique<Lexer>();
    std::string path {"/home/ethan-turnbull/projects/EVA-Lanuage-and-Compiler/sample_programs/addition.eva"};
    std::vector<Token> tokens = lexer->lex(path);

    // Running the parser 
    std::unique_ptr<Parser> parser = std::make_unique<Parser>(std::move(tokens));
     
    return 0;
}
