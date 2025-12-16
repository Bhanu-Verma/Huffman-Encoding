#ifndef DECODE_HPP
#define DECODE_HPP

#include <string>
#include "tree.hpp"

namespace Decoder{
    std::string decode_string(const std::string& str);
    std::string read_from_file(const std::string& file_path);
}

#endif