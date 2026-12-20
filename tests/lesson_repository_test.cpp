#include "lesson_repository.h"

#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

namespace academy {
namespace {

class TempFile {
 public:
  explicit TempFile(const std::string& content) {
    const auto suffix = std::chrono::steady_clock::now()
                            .time_since_epoch()
                            .count();
    path_ = std::filesystem::temp_directory_path() /
            ("oppo_pr3_" + std::to_string(suffix) + ".txt");
    std::ofstream output(path_, std::ios::binary);
    output << content;
  }

  ~TempFile() { std::filesystem::remove(path_); }
  const std::filesystem::path& Path() const { return path_; }

 private:
  std::filesystem::path path_;
};

TEST(LessonRepositoryTest, LoadsValidLinesAndCollectsErrors) {
  const TempFile file(
      "2024.05.01 \"A-101\" \"Ivanov I.I.\"\n"
      "not a lesson\n"
      "\n"
      "2024.06.02 \"B-202\" \"Petrova A.S.\"\r\n");
  const LessonParser parser;
  const LessonRepository repository(file.Path());
  const auto result = repository.Load(parser);

  ASSERT_EQ(result.lessons.size(), 2U);
  ASSERT_EQ(result.errors.size(), 1U);
  EXPECT_EQ(result.errors[0].line_number, 2U);
  EXPECT_EQ(result.lessons[1].Teacher(), "Petrova A.S.");
}

TEST(LessonRepositoryTest, ReturnsEmptyResultForEmptyFile) {
  const TempFile file("");
  const LessonParser parser;
  const LessonRepository repository(file.Path());
  const auto result = repository.Load(parser);
  EXPECT_TRUE(result.lessons.empty());
  EXPECT_TRUE(result.errors.empty());
}

TEST(LessonRepositoryTest, ThrowsForMissingFile) {
  const LessonParser parser;
  const LessonRepository repository("file_that_does_not_exist.txt");
  EXPECT_THROW(repository.Load(parser), std::runtime_error);
}

}  // namespace
}  // namespace academy
