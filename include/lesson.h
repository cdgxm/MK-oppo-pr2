#pragma once

#include <string>

namespace academy {

/// Данные одного учебного занятия.
/// При создании объекта проверяются дата, аудитория и ФИО преподавателя.
class Lesson {
 public:
  /// Создает занятие или выбрасывает std::invalid_argument для неверных данных.
  Lesson(int year, unsigned month, unsigned day, std::string classroom,
         std::string teacher);

  /// Возвращает год проведения занятия.
  [[nodiscard]] int Year() const noexcept;
  /// Возвращает месяц проведения занятия.
  [[nodiscard]] unsigned Month() const noexcept;
  /// Возвращает день проведения занятия.
  [[nodiscard]] unsigned Day() const noexcept;
  /// Возвращает номер аудитории.
  [[nodiscard]] const std::string& Classroom() const noexcept;
  /// Возвращает ФИО преподавателя.
  [[nodiscard]] const std::string& Teacher() const noexcept;
  /// Возвращает дату в формате ДД.ММ.ГГГГ.
  [[nodiscard]] std::string Date() const;

 private:
  int year_;
  unsigned month_;
  unsigned day_;
  std::string classroom_;
  std::string teacher_;
};

}  // namespace academy
