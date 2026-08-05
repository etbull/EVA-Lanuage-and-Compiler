# General Notes

## Overview

The goal is to make a transpiled programming language, written mostly in c++.
I will NOT be using AI for this project (other than to spot syntax errors etc). 

## Required Components

1. Lexer: Turns text into a list of tokens
2. Parser: Turns the tokens into a tree with precedence in-built
3. Resolver: Walk the tree once and figure out what every variable refers to. 
4. Interpreter: Walk the tree again and actually do each thing

## Key Language Features

Colloquially, the language could be defined as "Vector Oriented" rather than "Object Oriented". The default data structure is a vector. Most operations are vectorised, as such, the use of a for loop is discoured, while loop is generally not needed etc. 

Specfic features include:
- Every vector is an object in a class, where there is the vector and it's shape
- There is scalar extension, so v + 1 works becasue 1 will be streached to fit the shape
- * will by default do element wise multiplication, ** will by default to matrix multiplication
- Broadcasting occurs where either m or n in mxn matrix is the same, with warning

## Misc Feature Choices
- Blah Blah Blah

## Lexer
- The lexer slurps the target file, reading it from disk buffer to memory efficiently
- It then loops over that output, creating tokens
- It creates tokens by pushing characters to a buffer, then creating a token using the buffer and then clearing it
- It looks for alphabetic characters, and will fill the buffer with them until interrupted
- It will also fill the buffer with numbers until interrupted
- It only fills the buffer with single symbols before pushing it to a token, unless the symbols are in the double symbol unordered map. 

## Parser