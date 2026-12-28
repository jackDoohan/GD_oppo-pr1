#include <gtest/gtest.h>

#include <vector>

#include "file_service.h"

namespace {

std::vector<FileRecord> SampleRecords() {
    return {
        FileRecord("a.txt", 2024, 3, 15, 10),
        FileRecord("b.txt", 2024, 3, 15, 20),
        FileRecord("c.txt", 2012, 3, 1, 30),
    };
}

}  // namespace

TEST(FileServiceTest, AllReturnsEveryRecord) {
    FileService service(SampleRecords());
    EXPECT_EQ(service.All().size(), 3u);
}

TEST(FileServiceTest, FilterByDateFindsAllMatches) {
    FileService service(SampleRecords());
    const std::vector<FileRecord> found = service.FilterByDate(2024, 3, 15);
    ASSERT_EQ(found.size(), 2u);
    EXPECT_EQ(found[0].GetName(), "a.txt");
    EXPECT_EQ(found[1].GetName(), "b.txt");
}

TEST(FileServiceTest, FilterByDateFindsSingleMatch) {
    FileService service(SampleRecords());
    const std::vector<FileRecord> found = service.FilterByDate(2012, 3, 1);
    ASSERT_EQ(found.size(), 1u);
    EXPECT_EQ(found[0].GetName(), "c.txt");
}

TEST(FileServiceTest, FilterByDateWithoutMatchesIsEmpty) {
    FileService service(SampleRecords());
    EXPECT_TRUE(service.FilterByDate(2020, 1, 1).empty());
}

TEST(FileServiceTest, FilterOnEmptyServiceIsEmpty) {
    FileService service({});
    EXPECT_TRUE(service.All().empty());
    EXPECT_TRUE(service.FilterByDate(2024, 3, 15).empty());
}

TEST(FileServiceTest, FilterDoesNotChangeStoredRecords) {
    FileService service(SampleRecords());
    service.FilterByDate(2024, 3, 15);
    EXPECT_EQ(service.All().size(), 3u);
}
