#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "file_record.h"

TEST(FileRecordTest, ValidRecordStoresFields) {
    FileRecord record("report.docx", 2024, 3, 15, 15234);
    EXPECT_EQ(record.GetName(), "report.docx");
    EXPECT_EQ(record.GetYear(), 2024);
    EXPECT_EQ(record.GetMonth(), 3);
    EXPECT_EQ(record.GetDay(), 15);
    EXPECT_EQ(record.GetSize(), 15234);
}

TEST(FileRecordTest, EmptyNameThrows) {
    EXPECT_THROW(FileRecord("", 2024, 3, 15, 10), std::invalid_argument);
}

TEST(FileRecordTest, BlankNameThrows) {
    EXPECT_THROW(FileRecord("   ", 2024, 3, 15, 10), std::invalid_argument);
}

TEST(FileRecordTest, NonexistentDateThrows) {
    EXPECT_THROW(FileRecord("a.txt", 2023, 2, 29, 10), std::invalid_argument);
}

TEST(FileRecordTest, LeapDayIsValid) {
    EXPECT_NO_THROW(FileRecord("a.txt", 2024, 2, 29, 10));
}

TEST(FileRecordTest, MonthOutOfRangeThrows) {
    EXPECT_THROW(FileRecord("a.txt", 2024, 13, 1, 10), std::invalid_argument);
}

TEST(FileRecordTest, DayOutOfRangeThrows) {
    EXPECT_THROW(FileRecord("a.txt", 2024, 4, 31, 10), std::invalid_argument);
}

TEST(FileRecordTest, NegativeSizeThrows) {
    EXPECT_THROW(FileRecord("a.txt", 2024, 3, 15, -1), std::invalid_argument);
}

TEST(FileRecordTest, ZeroSizeIsValid) {
    EXPECT_NO_THROW(FileRecord("empty.txt", 2024, 3, 15, 0));
}

TEST(FileRecordTest, HasDateMatchesOnlyExactDate) {
    FileRecord record("a.txt", 2024, 3, 15, 10);
    EXPECT_TRUE(record.HasDate(2024, 3, 15));
    EXPECT_FALSE(record.HasDate(2024, 3, 16));
    EXPECT_FALSE(record.HasDate(2023, 3, 15));
}

TEST(FileRecordTest, PrintUsesDayMonthYearFormat) {
    FileRecord record("a.txt", 2012, 3, 1, 5);
    std::ostringstream out;
    record.Print(out);
    EXPECT_NE(out.str().find("01.03.2012"), std::string::npos);
    EXPECT_NE(out.str().find("a.txt"), std::string::npos);
}
