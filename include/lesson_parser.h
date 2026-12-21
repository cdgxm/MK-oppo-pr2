#pragma once

#include <string>

#include "lesson.h"

namespace academy {

/// Преобразует текстовую запись в объект занятия.
class LessonParser {
 public:
  /// Разбирает одну строку целиком.
  /// \throw std::runtime_error Если формат строки или данные некорректны.
  [[nodiscard]] Lesson Parse(const std::string& line) const;
};

}  // namespace academy
