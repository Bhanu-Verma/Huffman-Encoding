#include <queue>
#include <bitset>
#include <iostream>
#include <fstream>
#include <algorithm>
#include "encode.hpp"
#include "constants.hpp"

std::string serialize_tree(const Huffman_Tree::Tree &tree) {
    using Tree_Ptr = std::shared_ptr<Huffman_Tree::Tree_Node>;

    auto char_to_bin_string = [](unsigned char ch) {
        std::string result = "";
        for(int i=7; i>=0; --i){
            if(ch & (1 << i)){
                result += '1';
            }
            else{
                result += '0';
            }
        }
        return result;
    };

    std::string result = "";
    std::queue<Tree_Ptr> q;
    q.push(tree.get_root());
    while (!q.empty())
    {
        int sz = q.size();
        while (sz--)
        {
            auto curr = q.front();
            q.pop();

            if(curr->is_leaf()){
                result += '1';
                result += char_to_bin_string(curr->ch);
            }   
            else{
                result += '0';
                q.push(curr->left);
                q.push(curr->right);
            }
        }
    }

    return result;
}

std::string Encoder::encode_string(const std::string &str, const Huffman_Tree::Tree &tree) {
    std::string result = serialize_tree(tree);

    for(auto ch: str){
        result += tree.get_code(ch);
    }
    return result;
}

void Encoder::write_into_file(const std::string &file_path, const std::string &text) {

    // Writing to the file in binary format not in text format
    // Here we always use write function not the streams
    std::ofstream output_stream { file_path, std::ios::binary};

    // 1. Write the string length first
    int string_length = text.size();
    output_stream.write(reinterpret_cast<const char*>(&string_length), sizeof(string_length));

    // 2. Write the string in a bit-packed format
    for(int i=0; i<string_length; i+=8){
        unsigned char ch = 0;
        for(int j=i; j<std::min(string_length, (i + Constants::BITS_PER_BYTE)); ++j){
            if(text[j] == '1'){
                ch |= (1 << (Constants::BITS_PER_BYTE - 1 - j + i));
            }
        }
        output_stream.write(reinterpret_cast<const char*>(&ch), sizeof(ch));
    }

    output_stream.close();
}

