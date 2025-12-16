#include "tree-node.hpp"

namespace Huffman_Tree{
    Tree_Node::Tree_Node(unsigned char ch_, int freq_, std::shared_ptr<Tree_Node> left_, std::shared_ptr<Tree_Node> right_)
    : ch { ch_ }
    , freq { freq_ }
    , left { left_ }
    , right { right_ }
    {}

    bool Tree_Node::is_leaf() const {
        return (!left) && (!right);
    }
}