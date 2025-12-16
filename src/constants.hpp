#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <string_view>

namespace Constants{
    inline constexpr int BITS_PER_BYTE = 8;
    inline constexpr int MAX_CHAR = 256;
    inline constexpr unsigned char SENTINAL_CHAR = 0;
    inline constexpr std::string_view ZERO = "0";
}

#endif