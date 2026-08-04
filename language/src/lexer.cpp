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
    private:
        std::string raw_data_;
        const std::unordered_set<std::string>  keywords{"if", "for", "while", "else"};
        const std::unordered_set<char> reserved_symbols{'+', '-', '*', '/', '='};
        const std::unordered_set<std::string> reserved_extended_symbols{"==", "<=", ">=", "++", "--"};

    public:
        // The main orchestration function
        void lex(const std::string& path){
            // Slurping file
            int slurp_result {slurp_file(path)}; // Do something with returned results...
            // Converting every element in file into token
            std::vector<Token> tokenizer_result {tokenizer()};

            // Debugging
            std::cout<< "Total num tokens: " << tokenizer_result.size() <<  "\n";
            for (Token t: tokenizer_result){
                std::cout<< t.value_ << "\n";
            }
        }

        // This 'slurps' (reads file from disk buffer to memory quickly)
        int slurp_file(const std::string& path){
            std::ifstream file(path); // Opening file

            if (!file.is_open()){  // Throw error if file not opening
                std::cerr << "ERROR: The given file (" << path << ") is not opening.\n";
                return 1;
            }

            std::stringstream buffer; // Creating buffer and reading file into it
            buffer << file.rdbuf();

            raw_data_ = buffer.str(); // converting buffer to string
    
            return 0;
        }

        // Checks if the buffer is a Variable = v, keyword = k, number = n, syntax = s
        char check_buffer(const std::string& buffer, char type){
            if (type == 'a'){
                // Checking if it is a variable or keyword
                if (keywords.contains(buffer)){
                    return 'v';
                } else {
                    return 'k';
                }
            }
            return type;
        }

        // Pushes token to lexer_output and clears buffer
        void push_token(std::string& buffer, char prev_type, auto& lexer_output){
            if (buffer.size() == 0){return;} // Find a better way than guarding here, good safe gaurd, shouldn't rely
            Token newToken{buffer, prev_type, 0,0};
            lexer_output.push_back(newToken);
            buffer.clear();
        }

        // This turns every element into a token
        std::vector<Token> tokenizer(){
            // For tracking current element  
            bool current_is_alpha {false};
            bool current_is_num {false};
            bool current_is_symbol {false};
            bool is_not_syntax_previously {false};
            // For tracking the previous elements type
            char prev_type; // Can be a = alpha, number = n, syntax = s, 
            // Buffer to push elements back onto and vector to store results
            std::vector<Token> lexer_output;
            std::string buffer;

            // Actually extracting elements 
            for (char c: raw_data_){
                // Pushing to buffer when end of a segment
                if (!std::ispunct(c) && !std::isalnum(c)){
                    if (buffer.size() != 0){
                        prev_type = check_buffer(buffer, prev_type);
                        push_token(buffer, prev_type, lexer_output);
                    }
                    continue;
                }
                // Checking if the current character is alpha numeric
                current_is_alpha = std::isalpha(static_cast<unsigned char>(c));
                current_is_num = std::isdigit(static_cast<unsigned char>(c));
                current_is_symbol = !current_is_alpha && !current_is_num;
                // Checking conditions for 3 different types of character 
                if (current_is_alpha){
                    if (buffer.size() != 0 && !(std::isalpha(static_cast<unsigned char>(buffer.back())))){
                        prev_type = check_buffer(buffer, prev_type);
                        push_token(buffer, prev_type, lexer_output);
                    }
                    buffer.push_back(c);
                    prev_type = 'a';
                } 


                if (current_is_num){
                    if (buffer.size() != 0 && !(std::isdigit(static_cast<unsigned char>(buffer.back())))){
                        prev_type = check_buffer(buffer, prev_type);
                        push_token(buffer, prev_type, lexer_output);
                    }
                    buffer.push_back(c);
                    prev_type = 'n';
                } 

                if (current_is_symbol){
                    is_not_syntax_previously = (std::isdigit(static_cast<unsigned char>(buffer.back())) || std::isalpha(static_cast<unsigned char>(buffer.back())));
                    if (buffer.size() != 0 && is_not_syntax_previously){
                        prev_type = check_buffer(buffer, prev_type);
                        push_token(buffer, prev_type, lexer_output);
                    }
                    // checking if it is a double symbol or not
                    if (!is_not_syntax_previously){
                        std::string temp{buffer.back(), c};
                        if (!reserved_extended_symbols.contains(temp)){
                            // previous buffer type garunteed to be symbol already
                            push_token(buffer, prev_type, lexer_output);
                        }
                    }
                    buffer.push_back(c);
                    prev_type = 's';
                } 
            }
            // Final buffer flush
            prev_type = check_buffer(buffer, prev_type);
            push_token(buffer, prev_type, lexer_output);
            return lexer_output;
        }
};


// Main function is for debugging and testing
int main(){
    Lexer obj;
    std::string path {"/home/ethan-turnbull/projects/EVA-Lanuage-and-Compiler/sample_programs/addition.eva"};
    obj.lex(path);
    return 0;
}
