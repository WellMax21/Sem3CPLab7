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
        std::vector<Task> tasks;
        for (auto& entry : bySize) {
            if (entry.second.size() > 1) tasks.push_back({std::move(entry.second), 0});
        }
        refine(tasks, result);

        for (auto& group : result) std::sort(group.begin(), group.end());
        std::sort(result.begin(), result.end());
        return result;
    }

private:
    using Candidates = std::vector<std::unique_ptr<FileBlocks>>;

    struct Task {
        Candidates files;
        std::size_t blockIndex;
    };

    void refine(std::vector<Task>& tasks, std::vector<DuplicateGroup>& result) const {
        while (!tasks.empty()) {
            Task task = std::move(tasks.back());
            tasks.pop_back();

            const std::size_t blockCount = task.files.front()->blockCount();
            while (true) {
                if (task.blockIndex == blockCount) {
                    DuplicateGroup group;
                    for (const auto& file : task.files) group.push_back(file->path());
                    result.push_back(std::move(group));
                    break;
                }

                std::map<std::string, Candidates> byHash;
                for (auto& file : task.files) {
                    const std::string& hash = file->blockHash(task.blockIndex);
                    byHash[hash].push_back(std::move(file));
                }

                const std::size_t next = task.blockIndex + 1;
                Candidates same;  // подгруппа, которую продолжаем в этом же цикле
                for (auto& entry : byHash) {
                    if (entry.second.size() < 2) continue;
                    if (same.empty()) same = std::move(entry.second);
                    else tasks.push_back({std::move(entry.second), next});
                }
                if (same.empty()) break;
                task.files = std::move(same);
                task.blockIndex = next;
            }
        }
    }

    const IHasher& hasher_;
    std::size_t blockSize_;
};