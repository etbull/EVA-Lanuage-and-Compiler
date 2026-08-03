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
            int tokenizer_result {tokenizer()};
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
                if (keywords.find(buffer) != keywords.end()){
                    return 'v';
                } else {
                    return 'k';
                }
            }
            return type;
        }

        // This turns every element into a token
        int tokenizer(){
            // For tracking current element  
            bool current_is_alpha {false};
            bool current_is_num {false};
            bool current_is_symbol {false};
            // For tracking the previous elements type
            char prev_type; // Can be a = alpha, number = n, syntax = s, 
            // Buffer to push elements back onto and vector to store results
            std::vector<Token> lexer_output;
            std::string buffer;

            // Actually extracting elements 
            for (char c: raw_data_){
                // Checking if the current character is alpha numeric
                current_is_alpha = std::isalpha(static_cast<unsigned char>(c));
                current_is_num = std::isdigit(static_cast<unsigned char>(c));
                current_is_symbol = !current_is_alpha && !current_is_num;
                // Checking conditions for 3 different types of character 
                if (current_is_alpha){
                    if (buffer.size() == 0 || std::isalpha(static_cast<unsigned char>(buffer.back()))){
                        buffer.push_back(c);
                        prev_type = 'a';
                    } else {
                        check_buffer(buffer, prev_type);
                    }
                }
                
                std::cout << c;
            }
            return 0;
        }
};


// Main function is for debugging and testing
int main(){
    Lexer obj;
    std::string path {"/home/ethan-turnbull/projects/EVA-Lanuage-and-Compiler/sample_programs/addition.eva"};
    obj.lex(path);
    return 0;
}
