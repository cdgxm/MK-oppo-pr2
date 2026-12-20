#pragma once

#include <string>

#include "lesson.h"

namespace academy {

class LessonParser {
 public:
  Lesson Parse(const std::string& line) const;
};

}  // namespace academy
