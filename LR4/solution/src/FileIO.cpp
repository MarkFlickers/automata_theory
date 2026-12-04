#include "FileIO.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>

std::string ReadSource(const std::filesystem::path& path) {
    const auto pathUtf8 = path.u8string();
    const std::string name(pathUtf8.begin(), pathUtf8.end());
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Не удалось открыть файл «" + name + "»");
    }

    std::string source(std::istreambuf_iterator<char>{input}, std::istreambuf_iterator<char>{});
    // Блокнот может сохранить файл в UTF-8 с BOM.
    if (source.starts_with("\xEF\xBB\xBF")) {
        source.erase(0, 3);
    }
    return source;
}
