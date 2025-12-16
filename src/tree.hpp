#ifndef TREE_HPP
#define TREE_HPP

#include <memory>
#include <vector>
#include "tree-node.hpp"
 
namespace Huffman_Tree{
    using Freq_Map = std::vector<int>;

    class Tree{
        std::shared_ptr<Tree_Node> m_root{};
        std::vector<std::string> binary_codes{};
        std::shared_ptr<Tree_Node> construct_tree(const std::string& text);
        void generate_codes_util(std::shared_ptr<Tree_Node> root, std::string& curr);

    public:
        Tree(const std::string& text);
        void generate_codes();
        void show_codes();
        std::string get_code(unsigned char ch) const;
        const std::shared_ptr<Tree_Node> get_root() const;
    };
}

#endif