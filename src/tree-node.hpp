#ifndef TREE_NODE_HPP
#define TREE_NODE_HPP

#include <memory>

namespace Huffman_Tree{
    struct Tree_Node{
        unsigned char ch;
        int freq;
        std::shared_ptr<Tree_Node> left;
        std::shared_ptr<Tree_Node> right;

        Tree_Node(unsigned char ch_, int freq_, std::shared_ptr<Tree_Node> left_=nullptr, std::shared_ptr<Tree_Node> right_=nullptr);
        bool is_leaf() const;
    };
}

#endif