#include <exception>
#include <iostream>

#include "DuplicateFinder.h"
#include "FileScanner.h"
#include "Hashers.h"
#include "Options.h"
#include "OptionsParser.h"

int main(int argc, char* argv[]) {
    try {
        Options options;
        if (!parseOptions(argc, argv, options)) return 0;

        const auto hasher = makeHasher(options.hashName);
        const auto files = FileScanner(options).scan();
        const auto groups = DuplicateFinder(*hasher, options.blockSize).find(files);

        bool firstGroup = true;
        for (const auto& group : groups) {
            if (!firstGroup) std::cout << '\n';
            firstGroup = false;
            for (const auto& path : group) std::cout << path.string() << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << "bayan: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
