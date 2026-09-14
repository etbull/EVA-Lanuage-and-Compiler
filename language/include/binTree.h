#pragma once

#include "../include/token.h"

class binTree{
    public:
        Token node; // The current value
        binTree& left_node; // address of left node  
        binTree& right_node; // address of right node

        // Constructor
        binTree(Token node, binTree& left_node, binTree& right_node) : 
            node(node), 
            left_node(left_node), 
            right_node(right_node)
        {}
};