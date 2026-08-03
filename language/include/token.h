#pragma once 

#include <string>

class Token{
    public:
        // Constructor for Token, remember, use std::move when discarding value after
        Token::Token(std::string value, char type, int line, int column)
            : value_(std::move(value)), type_(std::move(type)), line_(line), column_(column)
        {}

    private:
        std::string value_;  // The actual contents of the token 
        char type_; // Variable = v, keyword = k, number = n, syntax = s
        int line_ {0};  // Line and column for error tracking 
        int column_ {0};
};