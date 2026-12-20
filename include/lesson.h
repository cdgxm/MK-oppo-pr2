#pragma once

#include <string>

namespace academy {

class Lesson {
 public:
  Lesson(int year, unsigned month, unsigned day, std::string classroom,
         std::string teacher);

  int Year() const noexcept;
  unsigned Month() const noexcept;
  unsigned Day() const noexcept;
  const std::string& Classroom() const noexcept;
  const std::string& Teacher() const noexcept;
  std::string Date() const;

 private:
  int year_;
  unsigned month_;
  unsigned day_;
  std::string classroom_;
  std::string teacher_;
};

}  // namespace academy
