#include "lesson_parser.h"

#include "lesson.h"

#include <regex>
#include <stdexcept>
#include <string>

namespace academy {

Lesson LessonParser::Parse(const std::string& line) const {
  static const std::regex kLinePattern(
      R"re(^\s*([0-9]{4})\.([0-9]{1,2})\.([0-9]{1,2})\s+"([A-Za-z]{1,3}-[0-9]{1,3})"\s+"([^"]+)"\s*$)re");
  std::smatch match;
  if (!std::regex_match(line, match, kLinePattern)) {
    throw std::runtime_error(
        "Ожидался формат: ГГГГ.ММ.ДД \"А-101\" \"Преподаватель\"");
  }

  try {
    return Lesson(std::stoi(match[1].str()),
                  static_cast<unsigned>(std::stoi(match[2].str())),
                  static_cast<unsigned>(std::stoi(match[3].str())),
                  match[4].str(), match[5].str());
  } catch (const std::invalid_argument& error) {
    throw std::runtime_error(error.what());
  }
}

}  // namespace academy
