#pragma once 

#include <string>

class Token{
    public:
        std::string value_;  // The actual contents of the token 
        char type_; // Variable = v, keyword = k, number = n, syntax = s
        int line_ {0};  // Line and column for error tracking 
        int column_ {0};

        // Constructor for Token, remember, use std::move when discarding value after
        Token(std::string value, char type, int line, int column)
            : value_(std::move(value)), type_(std::move(type)), line_(line), column_(column)
        {}

        // Easy print function for debugging 
        void print(char type='v'){
            if (type == 'v') std::cout << value_ << "\n";
            else if (type == 't') std::cout << type_ << "\n";
        }
};