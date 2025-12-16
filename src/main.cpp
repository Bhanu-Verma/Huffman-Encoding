#include <iostream>
#include <fstream>
#include "file-reader.hpp"
#include "tree-node.hpp"
#include "tree.hpp"
#include "encode.hpp"
#include "decode.hpp"

int main(int argc, char* argv[]){
    if(argc != 4){
        return -1;
    }

    std::string mode = argv[1];
    std::string input_path = argv[2];
    std::string output_path = argv[3];

    if(mode == "encode"){
        std::string str = File_Reader::read_file(input_path);

        Huffman_Tree::Tree tree { str };
        tree.generate_codes();
        
        std::string encoded_string = Encoder::encode_string(str, tree);
        Encoder::write_into_file(output_path, encoded_string);
    }
    else if(mode == "decode"){
        std::string str = Decoder::read_from_file(input_path);
        
        std::ofstream output_stream { output_path };
        std::string original_text = Decoder::decode_string(str);
        output_stream << original_text;
        output_stream.close();
    }
    else{
        return -1;
    }
    
    return 0;
}   