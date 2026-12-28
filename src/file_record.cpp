#include "file_record.h"

#include <chrono>
#include <iomanip>
#include <stdexcept>
#include <utility>

namespace {

bool IsBlank(const std::string& text) {
    return text.find_first_not_of(" \t\r\n") == std::string::npos;
}

bool IsRealDate(int year, int month, int day) {
    namespace ch = std::chrono;
    if (month < 1 || month > 12 || day < 1 || day > 31) {
        return false;
    }
    return ch::year_month_day{ch::year{year},
                              ch::month{static_cast<unsigned>(month)},
                              ch::day{static_cast<unsigned>(day)}}
        .ok();
}

}  // namespace

FileRecord::FileRecord(std::string name, int year, int month, int day,
                       long long size)
    : name_(std::move(name)),
      year_(year),
      month_(month),
      day_(day),
      size_(size) {
    if (IsBlank(name_)) {
        throw std::invalid_argument("Пустое название файла");
    }
    if (!IsRealDate(year_, month_, day_)) {
        throw std::invalid_argument("Такой даты не существует");
    }
    if (size_ < 0) {
        throw std::invalid_argument("Размер не может быть отрицательным");
    }
}

const std::string& FileRecord::GetName() const { return name_; }
int FileRecord::GetYear() const { return year_; }
int FileRecord::GetMonth() const { return month_; }
int FileRecord::GetDay() const { return day_; }
long long FileRecord::GetSize() const { return size_; }

bool FileRecord::HasDate(int year, int month, int day) const {
    return year_ == year && month_ == month && day_ == day;
}

void FileRecord::Print(std::ostream& out) const {
    out << "Название файла: " << name_ << ", Дата создания: "
        << std::setfill('0') << std::setw(2) << day_ << "."
        << std::setw(2) << month_ << "." << std::setw(4) << year_
        << std::setfill(' ') << ", Размер: " << size_ << " байт" << std::endl;
}
