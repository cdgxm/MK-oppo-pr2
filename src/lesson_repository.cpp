#include "lesson_repository.h"

#include "lesson_parser.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <fstream>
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

LessonRepository::LessonRepository(std::filesystem::path path)
    : path_(std::move(path)) {}

LoadResult LessonRepository::Load(const LessonParser& parser) const {
  std::ifstream input(path_);
  if (!input) {
    throw std::runtime_error("Не удалось открыть файл: " + path_.string());
  }

  LoadResult result;
  std::string line;
  std::size_t line_number = 0;
  while (std::getline(input, line)) {
    ++line_number;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (IsBlank(line)) {
      continue;
    }

    try {
      result.lessons.push_back(parser.Parse(line));
    } catch (const std::exception& error) {
      result.errors.push_back(LoadError{line_number, error.what()});
    }
  }
  if (input.bad()) {
    throw std::runtime_error("Ошибка чтения файла: " + path_.string());
  }
  return result;
}

}  // namespace academy
