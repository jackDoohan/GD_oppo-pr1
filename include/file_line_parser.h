#pragma once

#include <string>

#include "file_record.h"

// Разбирает одну строку входного файла в объект FileRecord.
// Поля (название в кавычках, дата, размер) могут идти в любом порядке.
// При ошибке выбрасывает std::invalid_argument с описанием причины.
class FileLineParser {
public:
    FileRecord Parse(const std::string& line) const;
};
