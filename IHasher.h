#pragma once

#include <cstddef>
#include <memory>
#include <string>

class IHasher {
public:
    virtual ~IHasher() = default;

    virtual std::string hash(const char* data, std::size_t size) const = 0;
};
