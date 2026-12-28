#include <fstream>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "file_repository.h"
#include "file_service.h"

namespace {

const char* const kInputFile = "input.txt";
const char* const kOutputFile = "input1.txt";

void ShowMenu() {
    std::cout << "\n========== МЕНЮ ==========\n"
              << "1. Показать все файлы\n"
              << "2. Фильтр по дате\n"
              << "0. Выход\n"
              << "==========================\n"
              << "Выберите пункт: ";
}

void PrintRecords(const std::vector<FileRecord>& records, std::ostream& out) {
    for (const FileRecord& record : records) {
        record.Print(out);
    }
}

void PrintErrors(const std::vector<LineError>& errors) {
    for (const LineError& error : errors) {
        std::cout << "Строка " << error.lineNumber << ": " << error.message
                  << std::endl;
    }
}

void SaveToFile(const std::vector<FileRecord>& records,
                const std::string& filename) {
    std::ofstream fout(filename);
    if (!fout) {
        std::cout << "Не удалось открыть файл для записи.\n";
        return;
    }
    fout << "файлов прочитано: " << records.size() << "\n";
    PrintRecords(records, fout);
    std::cout << "Данные сохранены в " << filename << "\n";
}

std::optional<int> ParseInt(const std::string& text) {
    std::istringstream stream(text);
    int value;
    if (stream >> value && (stream >> std::ws).eof()) {
        return value;
    }
    return std::nullopt;
}

void FilterByDate(const FileService& service) {
    std::cout << "Введите дату (ГГГГ ММ ДД): ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return;
    }
    std::istringstream stream(line);
    int year, month, day;
    if (!(stream >> year >> month >> day) || !(stream >> std::ws).eof()) {
        std::cout << "Неверный формат даты.\n";
        return;
    }

    const std::vector<FileRecord> found = service.FilterByDate(year, month, day);
    if (found.empty()) {
        std::cout << "Файлы за " << std::setfill('0') << std::setw(2) << day
                  << "." << std::setw(2) << month << "." << year
                  << " не найдены.\n"
                  << std::setfill(' ');
        return;
    }
    PrintRecords(found, std::cout);
}

void RunMenu(const FileService& service) {
    std::string line;
    while (true) {
        ShowMenu();
        if (!std::getline(std::cin, line)) {
            return;
        }
        const std::optional<int> choice = ParseInt(line);
        if (!choice) {
            std::cout << "Неверный выбор. Попробуйте снова.\n";
            continue;
        }
        switch (*choice) {
            case 1:
                std::cout << "\nфайлов прочитано: " << service.All().size()
                          << "\n";
                PrintRecords(service.All(), std::cout);
                break;
            case 2:
                FilterByDate(service);
                break;
            case 0:
                std::cout << "До свидания!\n";
                return;
            default:
                std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        FileRepository repository(kInputFile);
        const LoadResult loaded = repository.Load();
        PrintErrors(loaded.errors);

        FileService service(loaded.records);
        SaveToFile(service.All(), kOutputFile);
        RunMenu(service);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
