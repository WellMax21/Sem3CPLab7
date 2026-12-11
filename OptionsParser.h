#pragma once

#include <iostream>
#include <stdexcept>

#include <boost/program_options.hpp>

#include "Options.h"

inline bool parseOptions(int argc, char* argv[], Options& options) {
    namespace po = boost::program_options;

    std::vector<std::string> include;
    std::vector<std::string> exclude;

    po::options_description desc("Параметры");
    desc.add_options()
        ("help,h", "справка")
        ("include,i", po::value<std::vector<std::string>>(&include)->multitoken(),
         "директории для сканирования (можно несколько)")
        ("exclude,e", po::value<std::vector<std::string>>(&exclude)->multitoken(),
         "директории, исключаемые из сканирования (можно несколько)")
        ("depth,d", po::value<int>(&options.depth)->default_value(-1),
         "уровень сканирования: 0 - только указанные директории, -1 - без ограничения")
        ("min-size,m", po::value<std::uintmax_t>(&options.minSize)->default_value(1),
         "минимальный размер файла в байтах")
        ("mask,M", po::value<std::vector<std::string>>(&options.masks)->multitoken(),
         "маски имён файлов, например *.txt (без учёта регистра); по умолчанию - любые")
        ("block-size,s", po::value<std::size_t>(&options.blockSize)->default_value(4096),
         "размер блока чтения S, байт")
        ("hash,H", po::value<std::string>(&options.hashName)->default_value("crc32"),
         "алгоритм хеширования блоков: crc32 или md5");

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, desc), vm);
    po::notify(vm);

    if (vm.count("help")) {
        std::cout << "Использование: bayan -i <dir> [<dir>...] [параметры]\n\n" << desc << '\n';
        return false;
    }
    if (include.empty()) throw std::invalid_argument("не указаны директории для сканирования (-i)");
    if (options.blockSize == 0) throw std::invalid_argument("размер блока должен быть больше 0");
    if (options.depth < -1) throw std::invalid_argument("уровень сканирования не может быть < -1");

    options.includeDirs.assign(include.begin(), include.end());
    options.excludeDirs.assign(exclude.begin(), exclude.end());
    return true;
}
