#pragma once 

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <vector>
#include <unordered_set>
#include <cctype>
#include "../include/token.h"

class Lexer{
    public:
        // The main orchestration function
        std::vector<Token> lex(const std::string& path);
    
    private:
        // Required Variables
        std::string raw_data_;
        const std::unordered_set<std::string>  keywords{"if", "for", "while", "else"};
        const std::unordered_set<char> reserved_symbols{'+', '-', '*', '/', '='};
        const std::unordered_set<std::string> reserved_extended_symbols{"==", "<=", ">=", "++", "--"};

        // This 'slurps' (reads file from disk buffer to memory quickly)
        int slurp_file(const std::string& path);
        // Checks if the buffer is a Variable = v, keyword = k, number = n, syntax = s
        char check_buffer(const std::string& buffer, char type);
        // Pushes token to lexer_output and clears buffer
        void push_token(std::string& buffer, char prev_type, std::vector<Token>& lexer_output);
        // Checks if empty segment and if so skips adding it as a token
        bool if_empty_segment(char c, std::string& buffer, char prev_type, std::vector<Token>& lexer_output);
        // Turns symbols in the buffer into tokens 
        void check_for_symbol(bool& current_is_symbol, bool& not_syntax_previously, std::string& buffer, char& prev_type, std::vector<Token>& lexer_output, char c);
        // Turns alphabetic characters in the buffer into tokens
        void check_for_alpha(bool current_is_alpha, std::string& buffer, char& prev_type, std::vector<Token>& lexer_output, char c);

        // Turns numeric characters in the buffer into tokens 
        void check_for_num(bool current_is_num, std::string& buffer, char& prev_type, std::vector<Token>& lexer_output, char c);
        // This turns every element into a token
        std::vector<Token> tokenizer();
};
