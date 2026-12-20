#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

#include "lesson.h"
#include "lesson_parser.h"

namespace academy {

struct LoadError {
  std::size_t line_number;
  std::string message;
};

struct LoadResult {
  std::vector<Lesson> lessons;
  std::vector<LoadError> errors;
};

class LessonRepository {
 public:
  explicit LessonRepository(std::filesystem::path path);

  LoadResult Load(const LessonParser& parser) const;

 private:
  std::filesystem::path path_;
};

}  // namespace academy
