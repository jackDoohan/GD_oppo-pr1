#include "file_repository.h"

#include <fstream>
#include <stdexcept>
#include <utility>

#include "file_line_parser.h"

namespace {

bool IsBlank(const std::string& text) {
    return text.find_first_not_of(" \t\r\n") == std::string::npos;
}

// Блокнот Windows может добавить в начало UTF-8 файла метку BOM.
void StripBom(std::string& line) {
    static const std::string bom = "\xEF\xBB\xBF";
    if (line.compare(0, bom.size(), bom) == 0) {
        line.erase(0, bom.size());
    }
}

}  // namespace

FileRepository::FileRepository(std::string path) : path_(std::move(path)) {}

LoadResult FileRepository::Load() const {
    std::ifstream input(path_);
    if (!input) {
        throw std::runtime_error("Не удалось открыть файл: " + path_);
    }

    FileLineParser parser;
    LoadResult result;
    std::string line;
    int lineNumber = 0;

    while (std::getline(input, line)) {
        ++lineNumber;
        if (lineNumber == 1) {
            StripBom(line);
        }
        if (IsBlank(line)) {
            continue;
        }
        try {
            result.records.push_back(parser.Parse(line));
        } catch (const std::invalid_argument& e) {
            result.errors.push_back({lineNumber, e.what()});
        }
    }
    return result;
}
