#pragma once

#include <algorithm>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "FileBlocks.h"
#include "IHasher.h"

using DuplicateGroup = std::vector<std::filesystem::path>;

class DuplicateFinder {
public:
    explicit DuplicateFinder(const IHasher& hasher, std::size_t blockSize)
        : hasher_(hasher), blockSize_(blockSize) {}

    std::vector<DuplicateGroup> find(const std::vector<std::filesystem::path>& files) const {
        std::map<std::uintmax_t, std::vector<std::unique_ptr<FileBlocks>>> bySize;
        for (const auto& path : files) {
            const auto size = std::filesystem::file_size(path);
            bySize[size].push_back(std::make_unique<FileBlocks>(path, size, blockSize_, hasher_));
        }

        std::vector<DuplicateGroup> result;
        for (auto& entry : bySize) {
            if (entry.second.size() > 1) refine(entry.second, 0, result);
        }

        for (auto& group : result) std::sort(group.begin(), group.end());
        std::sort(result.begin(), result.end());
        return result;
    }

private:
    using Candidates = std::vector<std::unique_ptr<FileBlocks>>;

    void refine(Candidates& candidates, std::size_t blockIndex,
                std::vector<DuplicateGroup>& result) const {
        if (blockIndex == candidates.front()->blockCount()) {
            DuplicateGroup group;
            for (const auto& file : candidates) group.push_back(file->path());
            result.push_back(std::move(group));
            return;
        }

        std::map<std::string, Candidates> byHash;
        for (auto& file : candidates) {
            byHash[file->blockHash(blockIndex)].push_back(std::move(file));
        }
        for (auto& entry : byHash) {
            if (entry.second.size() > 1) refine(entry.second, blockIndex + 1, result);
        }
    }

    const IHasher& hasher_;
    std::size_t blockSize_;
};
