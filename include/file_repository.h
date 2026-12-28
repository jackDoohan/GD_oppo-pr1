#pragma once

#include <string>
#include <vector>

#include "file_record.h"

// Ошибка в конкретной строке входного файла.
struct LineError {
    int lineNumber;
    std::string message;
};

// Результат чтения: корректные записи и список ошибок по строкам.
struct LoadResult {
    std::vector<FileRecord> records;
    std::vector<LineError> errors;
};

// Читает входной файл. Неверные строки не прерывают чтение:
// они попадают в список ошибок, остальные записи загружаются.
// Если файл открыть нельзя, выбрасывает std::runtime_error.
class FileRepository {
public:
    explicit FileRepository(std::string path);

    LoadResult Load() const;

private:
    std::string path_;
};
