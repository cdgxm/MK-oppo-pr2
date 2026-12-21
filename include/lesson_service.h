#pragma once

#include <string>
#include <vector>

#include "lesson.h"

namespace academy {

/// Операции над коллекцией учебных занятий.
class LessonService {
 public:
  /// Устойчиво сортирует занятия по ФИО преподавателя.
  void SortByTeacher(std::vector<Lesson>& lessons) const;
  /// Возвращает занятия, которые проходят в указанной аудитории.
  [[nodiscard]] std::vector<Lesson> FilterByClassroom(
      const std::vector<Lesson>& lessons,
      const std::string& classroom) const;
};

}  // namespace academy
