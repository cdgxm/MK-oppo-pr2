#include "lesson_service.h"

#include "lesson.h"

#include <algorithm>
#include <string>
#include <vector>

namespace academy {

void LessonService::SortByTeacher(std::vector<Lesson>& lessons) const {
  std::stable_sort(lessons.begin(), lessons.end(),
                   [](const Lesson& left, const Lesson& right) {
                     return left.Teacher() < right.Teacher();
                   });
}

std::vector<Lesson> LessonService::FilterByClassroom(
    const std::vector<Lesson>& lessons, const std::string& classroom) const {
  std::vector<Lesson> filtered;
  filtered.reserve(lessons.size());
  for (const auto& lesson : lessons) {
    if (lesson.Classroom() == classroom) {
      filtered.push_back(lesson);
    }
  }
  return filtered;
}

}  // namespace academy
