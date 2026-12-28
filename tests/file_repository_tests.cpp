#include <gtest/gtest.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

#include "file_repository.h"

namespace {

// Временный файл, который удаляется при выходе из теста.
class TempFile {
public:
    explicit TempFile(const std::string& content) {
        path_ = (std::filesystem::temp_directory_path() /
                 ("file_repo_test_" + std::to_string(counter_++) + ".txt"))
                    .string();
        std::ofstream out(path_, std::ios::binary);
        out << content;
    }
    ~TempFile() { std::remove(path_.c_str()); }
    const std::string& path() const { return path_; }

private:
    static inline int counter_ = 0;
    std::string path_;
};

}  // namespace

TEST(FileRepositoryTest, LoadsValidLines) {
    TempFile file(
        "\"report.docx\" 2024.03.15 15234\n"
        "2024.03.15 \"an.vbtb\" 123112\n"
        "123122 2012-3-1 \"sa.txt\"\n");
    const LoadResult result = FileRepository(file.path()).Load();
    EXPECT_EQ(result.records.size(), 3u);
    EXPECT_TRUE(result.errors.empty());
}

TEST(FileRepositoryTest, CollectsErrorsWithLineNumbers) {
    TempFile file(
        "\"a.txt\" 2024.03.15 10\n"
        "\"b.txt\" 2023.02.29 10\n"
        "\"c.txt\" 2024.01.01\n");
    const LoadResult result = FileRepository(file.path()).Load();
    ASSERT_EQ(result.errors.size(), 2u);
    EXPECT_EQ(result.errors[0].lineNumber, 2);
    EXPECT_EQ(result.errors[1].lineNumber, 3);
    EXPECT_EQ(result.records.size(), 1u);
}

TEST(FileRepositoryTest, ValidLinesAfterErrorAreStillLoaded) {
    TempFile file(
        "мусор\n"
        "\"a.txt\" 2024.03.15 10\n");
    const LoadResult result = FileRepository(file.path()).Load();
    EXPECT_EQ(result.errors.size(), 1u);
    EXPECT_EQ(result.records.size(), 1u);
}

TEST(FileRepositoryTest, EmptyLinesAreSkipped) {
    TempFile file(
        "\n"
        "\"a.txt\" 2024.03.15 10\n"
        "   \n"
        "\n");
    const LoadResult result = FileRepository(file.path()).Load();
    EXPECT_EQ(result.records.size(), 1u);
    EXPECT_TRUE(result.errors.empty());
}

TEST(FileRepositoryTest, EmptyFileGivesNothing) {
    TempFile file("");
    const LoadResult result = FileRepository(file.path()).Load();
    EXPECT_TRUE(result.records.empty());
    EXPECT_TRUE(result.errors.empty());
}

TEST(FileRepositoryTest, WindowsLineEndingsAreSupported) {
    TempFile file(
        "\"a.txt\" 2024.03.15 10\r\n"
        "\"b.txt\" 2024.03.16 20\r\n");
    const LoadResult result = FileRepository(file.path()).Load();
    EXPECT_EQ(result.records.size(), 2u);
    EXPECT_TRUE(result.errors.empty());
}

TEST(FileRepositoryTest, Utf8BomAtStartIsIgnored) {
    TempFile file("\xEF\xBB\xBF\"a.txt\" 2024.03.15 10\n");
    const LoadResult result = FileRepository(file.path()).Load();
    EXPECT_EQ(result.records.size(), 1u);
    EXPECT_TRUE(result.errors.empty());
}

TEST(FileRepositoryTest, MissingFileThrowsRuntimeError) {
    FileRepository repository("this_file_does_not_exist_12345.txt");
    EXPECT_THROW(repository.Load(), std::runtime_error);
}
