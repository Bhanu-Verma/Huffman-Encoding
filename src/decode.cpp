#include <cassert>
#include <queue>
#include <memory>
#include <bitset>
#include <algorithm>
#include <iostream>
#include <fstream>
#include "decode.hpp"
#include "constants.hpp"
#include "tree-node.hpp"

/**
 * Constructs the tree again.
 * iterator is passed by reference after the execution it points to the character where encoded text starts
 */
std::shared_ptr<Huffman_Tree::Tree_Node> reconstruct_tree(const std::string& str, int& i){
    using Tree_Ptr = std::shared_ptr<Huffman_Tree::Tree_Node>;

    auto bin_string_to_char = [](const std::string& str) -> unsigned char {
        unsigned char ch = 0;
        for(int i=0; i<str.size(); ++i){
            if(str[i] == '1'){
                ch |= (1 << (7-i));
            }
        }
        return ch;
    };

    std::queue<Tree_Ptr> q;
    Tree_Ptr root = nullptr;

    for(; i<str.size(); ++i){
        Tree_Ptr new_node = nullptr;
        bool to_push = false;
        if(str[i] == '0'){
            new_node = std::make_shared<Huffman_Tree::Tree_Node>(Constants::SENTINAL_CHAR, 0, nullptr, nullptr);
            to_push = true;
        }
        else if(str[i] == '1'){
            // Take the next 8 bits and construct char from them
            std::string char_string = "";
            ++i;
            for(int j=0; j<8; ++j){
                char_string += str[i];
                ++i;
            }
            --i;
            unsigned char ch = bin_string_to_char(char_string);
            new_node = std::make_shared<Huffman_Tree::Tree_Node>(ch, 0, nullptr, nullptr);
        }

        if(!q.empty()){
            auto parent = q.front();
            if(!parent->left){
                parent->left = new_node;
            }
            else{
                parent->right = new_node;
                q.pop();
            }
        }
        else{
            root = new_node;
        }
        if(to_push){
            q.push(new_node);
        }
        if(q.empty()){
            ++i;
            return root;
        }
    }

    return root;
}   

std::string Decoder::decode_string(const std::string &str) {

    int i = 0;
    std::string result = "";
    std::shared_ptr<Huffman_Tree::Tree_Node> root = reconstruct_tree(str, i);
    std::shared_ptr<Huffman_Tree::Tree_Node> curr = root;

    // Handle the case when only one node is present
    if(curr->is_leaf()){
        for( ; i<str.size(); ++i){
            assert(str[i] == '0');
            result += curr->ch;
        }
        return result;
    }

    while (i < str.size())
    {
        if(str[i] == '0'){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }
        
        if(curr->is_leaf()){
            result += curr->ch;
            curr = root;
        }
        ++i;
    }

    return result;
}

std::string Decoder::read_from_file(const std::string &file_path) {
    std::ifstream input_stream { file_path, std::ios::binary };

    int length;
    input_stream.read(reinterpret_cast<char*>(&length), sizeof(length));

    std::string encoded_text = "";
    while (true)
    {
        unsigned char ch;
        input_stream.read(reinterpret_cast<char*>(&ch), sizeof(ch));
        for(int i=0; i<std::min(length, Constants::BITS_PER_BYTE); ++i){
            if((ch >> (Constants::BITS_PER_BYTE - i - 1)) & 1){
                encoded_text += '1';
            }
            else{
                encoded_text += '0';
            }
        }
        length -= Constants::BITS_PER_BYTE;
        if(length <= 0) break;
    }

    input_stream.close();
    return encoded_text;
}
