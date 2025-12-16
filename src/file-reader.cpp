#include <fstream>
#include <string>
#include <iostream>
#include "file-reader.hpp"

std::string File_Reader::read_file(const std::string& file_path){
    std::string input_string = "";
    try
    {
        std::ifstream input_file_stream { file_path };
        char ch{};
        while (input_file_stream.get(ch))
        {
            input_string += ch;
        }
        input_file_stream.close();
    }
    catch(const std::exception& e)
    {
        std::cerr << "Error while reading the input file\n";
    }
    return input_string;
}