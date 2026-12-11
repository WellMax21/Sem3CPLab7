#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

struct Options {
    std::vector<std::filesystem::path> includeDirs; 
    std::vector<std::filesystem::path> excludeDirs;
    int depth = -1;                                  
    std::uintmax_t minSize = 1;                     
    std::vector<std::string> masks;                  
    std::size_t blockSize = 4096;                    
    std::string hashName = "crc32";                  
};
