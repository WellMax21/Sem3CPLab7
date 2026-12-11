#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "IHasher.h"

class FileBlocks {
public:
    FileBlocks(std::filesystem::path path, std::uintmax_t fileSize, std::size_t blockSize,
               const IHasher& hasher)
        : path_(std::move(path)),
          blockCount_((fileSize + blockSize - 1) / blockSize),
          blockSize_(blockSize),
          hasher_(hasher) {}

    const std::filesystem::path& path() const { return path_; }
    std::uintmax_t blockCount() const { return blockCount_; }

    const std::string& blockHash(std::size_t index) {
        while (hashes_.size() <= index) readNextBlock();
        return hashes_[index];
    }

private:
    void readNextBlock() {
        std::ifstream stream;
        stream.rdbuf()->pubsetbuf(nullptr, 0); 
        stream.open(path_, std::ios::binary);
        if (!stream) throw std::runtime_error("не удалось открыть файл: " + path_.string());
        stream.seekg(static_cast<std::streamoff>(hashes_.size() * blockSize_));

        std::vector<char> buffer(blockSize_, '\0'); 
        stream.read(buffer.data(), static_cast<std::streamsize>(blockSize_));
        hashes_.push_back(hasher_.hash(buffer.data(), blockSize_));
    }

    std::filesystem::path path_;
    std::uintmax_t blockCount_;
    std::size_t blockSize_;
    const IHasher& hasher_;
    std::vector<std::string> hashes_;
};
