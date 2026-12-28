#pragma once

#include <ostream>
#include <string>

// Запись о файле: название, дата создания и размер в байтах.
// Конструктор проверяет данные и выбрасывает std::invalid_argument,
// поэтому существующий объект FileRecord всегда корректен.
class FileRecord {
public:
    FileRecord(std::string name, int year, int month, int day, long long size);

    const std::string& GetName() const;
    int GetYear() const;
    int GetMonth() const;
    int GetDay() const;
    long long GetSize() const;

    bool HasDate(int year, int month, int day) const;
    void Print(std::ostream& out) const;

private:
    std::string name_;
    int year_;
    int month_;
    int day_;
    long long size_;
};
