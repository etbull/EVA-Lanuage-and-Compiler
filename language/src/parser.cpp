#include "../include/parser.h"

void Parser::parse(std::vector<Token> lexer){
    lexer_output_ = lexer;
    ingest_token();
}

void Parser::ingest_token(){
    Token token = lexer_output_[current_index_];
    // Looking ahead to determine if the token is an assignment
    Token next_token = look_forward(1);
    if (token.type_ == 'v' && next_token.value_ == "="){
        assignment();
    }
}

void Parser::assignment(){
    // ?
}

Token Parser::look_forward(int amount){
    if ((current_index_ + amount) < lexer_output_.size()){
        return lexer_output_[current_index_+amount];
    }
    std::cout << "Cannot Look Forward to next token, does not exist...\n";
}

// For debugging purposes and testing!
int main(){
    std::string path {"/home/ethan-turnbull/projects/EVA-Lanuage-and-Compiler/sample_programs/addition.eva"};
    Lexer lexer;
    std::vector<Token> lexer_output {lexer.lex(path)};
    
    Parser parser;
    parser.parse(lexer_output);

    return 0;
}