#pragma once

#include "../include/token.h"

class binTree{
    public:
        Token node; // The current value
        Token& left_node; // address of left node
        Token& right_node; // address of right node
};