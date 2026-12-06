#include "../include/parser.h"

// Constructor, takes in buffer, moves it in O(1) time
Parser::Parser(std::vector<Token> tokens) : buffer(std::move(tokens))
{}

/*
 * Primary parser functions
 * No parameters or return values
 * Uses a recursive descent approach 
 */
void Parser::paste(){
    // Printing out the buffer for debugging
    bool debugging {true};
    if (debugging) this->printBuffer(); 
}

// Checks to see if the next token is the last one
bool Parser::isAtEnd(){
   if (cursor+1 >= buffer.size()-1) return true;
   return false;
}

// Peeks at the next token
Token& Parser::peek(){
    if (!this->isAtEnd()){
        return buffer[cursor+1];
    }

}

// Reutnr the type of a token
std::string typeReturn(const Token& token){
    TokenType type {token.type_}; 
    switch (type) {
        case TokenType::Let:        return "Let";
        case TokenType::Int:        return "Int";
        case TokenType::Identifyer: return "Identifyer";
        case TokenType::Number:     return "Number";
        case TokenType::Plus:       return "Plus";
        case TokenType::Minus:      return "Minus";
        case TokenType::Star:       return "Star";
        case TokenType::Slash:      return "Slash";
        case TokenType::Equals:     return "Equals";
        case TokenType::LeftParen:  return "LeftParen";
        case TokenType::RightParen: return "RightParen";
        case TokenType::Semicolon:  return "Semicolon";
        case TokenType::EndOfFile:  return "EndOfFile";
    }
}

/*
 * Prints the buffer as a debugging measure
 * No parameters or return values
 * */
void Parser::printBuffer(){
    if (this->buffer.size() == 0) std::cout << "Buffer is empty";
    else {
        for (const Token& i: this->buffer){
            std::cout << typeReturn(i) << "   |   " << i.value_ << "\n";
        }
    }
}


// Main for testing and de-bugging
int main(){
    // Creating the lexer and getting tokens
    std::unique_ptr<Lexer> lexer = std::make_unique<Lexer>();
    std::string path {"/home/ethan-turnbull/projects/EVA-Lanuage-and-Compiler/sample_programs/addition.eva"};
    std::vector<Token> tokens = lexer->lex(path);

    // Running the parser 
    std::unique_ptr<Parser> parser = std::make_unique<Parser>(std::move(tokens));
    parser->paste();
    return 0;
}
