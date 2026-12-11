#pragma once

#include <boost/crc.hpp>
#include <boost/uuid/detail/md5.hpp>

#include <stdexcept>

#include "IHasher.h"

class Crc32Hasher : public IHasher {
public:
    std::string hash(const char* data, std::size_t size) const override {
        boost::crc_32_type crc;
        crc.process_bytes(data, size);
        const auto value = crc.checksum();
        return std::string(reinterpret_cast<const char*>(&value), sizeof(value));
    }
};

class Md5Hasher : public IHasher {
public:
    std::string hash(const char* data, std::size_t size) const override {
        boost::uuids::detail::md5 md5;
        md5.process_bytes(data, size);
        boost::uuids::detail::md5::digest_type digest;
        md5.get_digest(digest);
        return std::string(reinterpret_cast<const char*>(&digest), sizeof(digest));
    }
};

inline std::unique_ptr<IHasher> makeHasher(const std::string& name) {
    if (name == "crc32") return std::make_unique<Crc32Hasher>();
    if (name == "md5") return std::make_unique<Md5Hasher>();
    throw std::invalid_argument("неизвестный алгоритм хеширования: " + name +
                                " (доступны: crc32, md5)");
}
