#pragma once

#include <string>
#include <vector>

#include "lesson.h"

namespace academy {

class LessonService {
 public:
  void SortByTeacher(std::vector<Lesson>& lessons) const;
  std::vector<Lesson> FilterByClassroom(
      const std::vector<Lesson>& lessons,
      const std::string& classroom) const;
};

}  // namespace academy
