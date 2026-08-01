#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>

class Lexer{
    public:
        // This 'slurps' (reads file from disk buffer to memory quickly)
        std::string slurp_file(const std::string& path){
            std::ifstream file(path); // Opening file

            if (!file.is_open()){  // Throw error if file not opening
                std::cerr << "ERROR: The given file (" << path << ") is not opening.\n";
                std::exit(EXIT_FAILURE);
            }

            std::stringstream buffer; // Creating buffer and reading file into it
            buffer << file.rdbuf();

            const std::string data = buffer.str(); // converting buffer to string
            std::cout << data;  // for debugging
            
            return data;
        }
};


// Main function is for debugging and testing
int main(){
    Lexer obj;
    std::string path {"/home/ethan-turnbull/projects/EVA-Lanuage-and-Compiler/sample_programs/addition.eva"};
    obj.slurp_file(path);
    return 0;
}
