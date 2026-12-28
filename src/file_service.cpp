#include "file_service.h"

#include <utility>

FileService::FileService(std::vector<FileRecord> records)
    : records_(std::move(records)) {}

const std::vector<FileRecord>& FileService::All() const { return records_; }

std::vector<FileRecord> FileService::FilterByDate(int year, int month,
                                                  int day) const {
    std::vector<FileRecord> result;
    for (const FileRecord& record : records_) {
        if (record.HasDate(year, month, day)) {
            result.push_back(record);
        }
    }
    return result;
}
