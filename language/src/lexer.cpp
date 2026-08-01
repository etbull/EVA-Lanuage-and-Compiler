#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>

class Lexer{
    private:
        std::string raw_data_;

    public:
        // The main orchestration function
        void lex(const std::string& path){
            // Slurping file
            int slurp_result {slurp_file(path)}; // Do something with returned results...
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

        // This turns every element into a token
        int tokenizer(){
            for (char c: raw_data_){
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
