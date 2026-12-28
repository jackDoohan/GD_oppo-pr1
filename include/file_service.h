#pragma once

#include <vector>

#include "file_record.h"

// Операции над набором записей: сейчас это фильтр по дате создания.
class FileService {
public:
    explicit FileService(std::vector<FileRecord> records);

    const std::vector<FileRecord>& All() const;
    std::vector<FileRecord> FilterByDate(int year, int month, int day) const;

private:
    std::vector<FileRecord> records_;
};
