#include <gtest/gtest.h>

#include <stdexcept>

#include "file_line_parser.h"

namespace {

void ExpectRecord(const FileRecord& record, const std::string& name, int year,
                  int month, int day, long long size) {
    EXPECT_EQ(record.GetName(), name);
    EXPECT_EQ(record.GetYear(), year);
    EXPECT_EQ(record.GetMonth(), month);
    EXPECT_EQ(record.GetDay(), day);
    EXPECT_EQ(record.GetSize(), size);
}

}  // namespace

TEST(FileLineParserTest, NameDateSize) {
    FileLineParser parser;
    ExpectRecord(parser.Parse("\"report.docx\" 2024.03.15 15234"),
                 "report.docx", 2024, 3, 15, 15234);
}

TEST(FileLineParserTest, DateNameSize) {
    FileLineParser parser;
    ExpectRecord(parser.Parse("2024.03.15 \"an.vbtb\" 123112"), "an.vbtb",
                 2024, 3, 15, 123112);
}

TEST(FileLineParserTest, SizeDateNameWithDashesAndShortParts) {
    FileLineParser parser;
    ExpectRecord(parser.Parse("123122 2012-3-1 \"sa.txt\""), "sa.txt", 2012, 3,
                 1, 123122);
}

TEST(FileLineParserTest, SeveralSpacesBetweenFields) {
    FileLineParser parser;
    ExpectRecord(parser.Parse("\"a.txt\"     2024.03.15      10"), "a.txt",
                 2024, 3, 15, 10);
}

TEST(FileLineParserTest, NameWithSpacesInsideQuotes) {
    FileLineParser parser;
    ExpectRecord(parser.Parse("\"my file.txt\" 2024.03.15 10"), "my file.txt",
                 2024, 3, 15, 10);
}

TEST(FileLineParserTest, TrailingCarriageReturnIsIgnored) {
    FileLineParser parser;
    EXPECT_NO_THROW(parser.Parse("\"a.txt\" 2024.03.15 10\r"));
}

TEST(FileLineParserTest, MissingNameThrows) {
    FileLineParser parser;
    EXPECT_THROW(parser.Parse("2024.03.15 15234"), std::invalid_argument);
}

TEST(FileLineParserTest, EmptyQuotedNameThrows) {
    FileLineParser parser;
    EXPECT_THROW(parser.Parse("\"\" 2024.03.15 10"), std::invalid_argument);
}

TEST(FileLineParserTest, MissingDateThrows) {
    FileLineParser parser;
    EXPECT_THROW(parser.Parse("\"a.txt\" 15234"), std::invalid_argument);
}

TEST(FileLineParserTest, MissingSizeThrows) {
    FileLineParser parser;
    EXPECT_THROW(parser.Parse("\"a.txt\" 2024.03.15"), std::invalid_argument);
}

TEST(FileLineParserTest, NonexistentDateThrows) {
    FileLineParser parser;
    EXPECT_THROW(parser.Parse("\"a.txt\" 2023.02.29 10"),
                 std::invalid_argument);
}

TEST(FileLineParserTest, ExtraTextThrows) {
    FileLineParser parser;
    EXPECT_THROW(parser.Parse("\"a.txt\" 2024.03.15 10 xyz"),
                 std::invalid_argument);
}

TEST(FileLineParserTest, EmptyLineThrows) {
    FileLineParser parser;
    EXPECT_THROW(parser.Parse(""), std::invalid_argument);
}
