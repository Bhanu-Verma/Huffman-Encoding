#ifndef ENCODE_HPP
#define ENCODE_HPP

#include <string>
#include "tree.hpp"

namespace Encoder{
    std::string encode_string(const std::string& str, const Huffman_Tree::Tree& tree);
    void write_into_file(const std::string& file_path, const std::string& text);
}

#endif