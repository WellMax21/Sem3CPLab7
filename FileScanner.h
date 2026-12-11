#pragma once

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <regex>
#include <set>
#include <string>
#include <vector>

#include "Options.h"

class FileScanner {
public:
    explicit FileScanner(const Options& options) : options_(options) {
        for (const auto& mask : options.masks) {
            masks_.emplace_back(globToRegex(mask), std::regex::icase);
        }
        for (const auto& dir : options.excludeDirs) excluded_.insert(normalize(dir));
    }

    std::vector<std::filesystem::path> scan() const {
        namespace fs = std::filesystem;
        std::set<fs::path> found;
        for (const auto& root : options_.includeDirs) {
            if (!fs::is_directory(root)) continue;
            if (isExcluded(root)) continue;
            walk(fs::path(normalize(root)), 0, found);
        }
        return std::vector<fs::path>(found.begin(), found.end());
    }

private:
    static std::filesystem::path normalize(const std::filesystem::path& p) {
        return std::filesystem::weakly_canonical(std::filesystem::absolute(p));
    }

    static std::string globToRegex(const std::string& glob) {
        std::string result;
        for (char c : glob) {
            switch (c) {
                case '*': result += ".*"; break;
                case '?': result += '.'; break;
                default:
                    if (std::isalnum(static_cast<unsigned char>(c)) || c == '_') {
                        result += c;
                    } else {
                        result += '\\';
                        result += c;
                    }
            }
        }
        return result;
    }

    bool isExcluded(const std::filesystem::path& dir) const {
        return excluded_.count(normalize(dir)) > 0;
    }

    bool matchesMask(const std::string& name) const {
        if (masks_.empty()) return true;
        return std::any_of(masks_.begin(), masks_.end(),
                           [&name](const std::regex& r) { return std::regex_match(name, r); });
    }

    void walk(const std::filesystem::path& dir, int level,
              std::set<std::filesystem::path>& found) const {
        namespace fs = std::filesystem;
        std::error_code ec;
        for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
            const fs::directory_entry& entry = *it;
            std::error_code statEc;
            if (entry.is_symlink(statEc)) continue;
            if (entry.is_directory(statEc)) {
                const bool deeperAllowed = options_.depth < 0 || level < options_.depth;
                if (deeperAllowed && !isExcluded(entry.path())) {
                    walk(entry.path(), level + 1, found);
                }
            } else if (entry.is_regular_file(statEc)) {
                const auto size = entry.file_size(statEc);
                if (statEc || size < options_.minSize || size == 0) continue;
                if (matchesMask(entry.path().filename().string())) found.insert(entry.path());
            }
        }
    }

    const Options& options_;
    std::vector<std::regex> masks_;
    std::set<std::filesystem::path> excluded_;
};
