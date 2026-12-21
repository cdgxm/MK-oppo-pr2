#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

#include "lesson.h"
#include "lesson_parser.h"

namespace academy {

/// Сведения о строке, которую не удалось разобрать.
struct LoadError {
  std::size_t line_number;  ///< Номер строки в исходном файле.
  std::string message;      ///< Причина ошибки.
};

/// Совокупный результат чтения файла.
struct LoadResult {
  std::vector<Lesson> lessons;    ///< Успешно загруженные занятия.
  std::vector<LoadError> errors;  ///< Ошибки разбора отдельных строк.
};

/// Загружает занятия из текстового файла.
class LessonRepository {
 public:
  /// Задает путь к файлу с исходными данными.
  explicit LessonRepository(std::filesystem::path path);

  /// Читает файл и собирает ошибки без остановки на отдельной строке.
  /// \throw std::runtime_error Если файл не открыт или произошла ошибка чтения.
  [[nodiscard]] LoadResult Load(const LessonParser& parser) const;

 private:
  std::filesystem::path path_;
};

}  // namespace academy
