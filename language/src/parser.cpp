#include "../include/parser.h"

void Parser::getBuffer(const Lexer& lexer){
    // code will go here
}

void Parser::paste(std::unique_ptr<Lexer> lexer){
    this->lexer_ptr = lexer;
}

// Main for testing and de-bugging

int main(){
    std::unique_ptr<Lexer> lexer = std::make_unique<Lexer>();
    std::string path {"~/projects/EVA-Language-and-Compiler/sample_programs/addition.eva"};
    
    std::unique_ptr<Parser> parser = std::make_unique<Parser>();
    parser->paste(lexer); 
    return 0;
}
