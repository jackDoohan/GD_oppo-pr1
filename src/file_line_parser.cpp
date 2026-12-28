#include "file_line_parser.h"

#include <regex>
#include <stdexcept>
#include <vector>

namespace {

// Ищет первое совпадение, сохраняет группы и вырезает найденный фрагмент
// из строки, чтобы следующие поля искались в оставшемся тексте.
bool FindAndRemove(std::string& text, const std::regex& re,
                   std::vector<std::string>& groups) {
    std::smatch match;
    if (!std::regex_search(text, match, re)) {
        return false;
    }
    groups.clear();
    for (size_t i = 1; i < match.size(); ++i) {
        groups.push_back(match[i].str());
    }
    text.erase(match.position(0), match.length(0));
    return true;
}

}  // namespace

FileRecord FileLineParser::Parse(const std::string& line) const {
    static const std::regex nameRe(R"re("([^"]*)")re");
    static const std::regex dateRe(
        R"re(([0-9]{4})[.-]([0-9]{1,2})[.-]([0-9]{1,2}))re");
    static const std::regex sizeRe(R"re(([0-9]{1,18}))re");

    std::string rest = line;
    std::vector<std::string> name, date, size;

    if (!FindAndRemove(rest, nameRe, name)) {
        throw std::invalid_argument("Не найдено название файла в кавычках");
    }
    if (!FindAndRemove(rest, dateRe, date)) {
        throw std::invalid_argument("Не найдена дата в формате ГГГГ.ММ.ДД");
    }
    if (!FindAndRemove(rest, sizeRe, size)) {
        throw std::invalid_argument("Не найден размер файла");
    }
    if (rest.find_first_not_of(" \t\r") != std::string::npos) {
        throw std::invalid_argument("Лишние символы в строке");
    }

    return FileRecord(name[0], std::stoi(date[0]), std::stoi(date[1]),
                      std::stoi(date[2]), std::stoll(size[0]));
}
