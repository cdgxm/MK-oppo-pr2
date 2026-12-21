#include "lesson.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <iomanip>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace academy {
namespace {

bool IsBlank(const std::string& text) {
  return std::all_of(text.begin(), text.end(), [](unsigned char symbol) {
    return std::isspace(symbol) != 0;
  });
}

}  // namespace

Lesson::Lesson(int year, unsigned month, unsigned day, std::string classroom,
               std::string teacher)
    : year_(year),
      month_(month),
      day_(day),
      classroom_(std::move(classroom)),
      teacher_(std::move(teacher)) {
  namespace chrono = std::chrono;

  if (year < 1 || year > 9999 ||
      !chrono::year_month_day{chrono::year{year}, chrono::month{month},
                              chrono::day{day}}
           .ok()) {
    throw std::invalid_argument("Несуществующая дата занятия");
  }

  static const std::regex kClassroomPattern(
      "^[A-Za-z]{1,3}-[0-9]{1,3}$");
  if (!std::regex_match(classroom_, kClassroomPattern)) {
    throw std::invalid_argument("Некорректный номер аудитории");
  }
  if (teacher_.empty() || IsBlank(teacher_)) {
    throw std::invalid_argument("ФИО преподавателя не должно быть пустым");
  }
}

int Lesson::Year() const noexcept { return year_; }
unsigned Lesson::Month() const noexcept { return month_; }
unsigned Lesson::Day() const noexcept { return day_; }
const std::string& Lesson::Classroom() const noexcept { return classroom_; }
const std::string& Lesson::Teacher() const noexcept { return teacher_; }

std::string Lesson::Date() const {
  std::ostringstream output;
  output << std::setfill('0') << std::setw(2) << day_ << "." << std::setw(2)
         << month_ << "." << year_;
  return output.str();
}

}  // namespace academy
