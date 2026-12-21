#include <clocale>
#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "lesson.h"
#include "lesson_parser.h"
#include "lesson_repository.h"
#include "lesson_service.h"

namespace {

void PrintLessons(const std::vector<academy::Lesson>& lessons) {
  if (lessons.empty()) {
    std::cout << "Ничего не найдено\n";
    return;
  }
  for (const auto& lesson : lessons) {
    std::cout << "    Учебное занятие    \n"
              << "Дата: " << lesson.Date() << "\n"
              << "Аудитория: " << lesson.Classroom() << "\n"
              << "Преподаватель: " << lesson.Teacher() << "\n";
  }
}

}  // namespace

int main() {
  setlocale(0, "");
  academy::LessonParser parser;
  academy::LessonRepository repository("input.txt");
  academy::LessonService service;

  academy::LoadResult loaded;
  try {
    loaded = repository.Load(parser);
  } catch (const std::exception& error) {
    std::cout << "Ошибка загрузки: " << error.what() << "\n";
    return 1;
  }

  for (const auto& error : loaded.errors) {
    std::cout << "Строка " << error.line_number
              << " пропущена: " << error.message << "\n";
  }

  std::vector<academy::Lesson> lessons = std::move(loaded.lessons);
  std::string choice;
  while (true) {
    std::cout << "\n    Меню    \n"
              << "1 - Показать все занятия\n"
              << "2 - Сортировать по преподавателю\n"
              << "3 - Фильтр по аудитории\n"
              << "0 - Выход\n"
              << "Выбор: ";
    if (!std::getline(std::cin, choice) || choice == "0") {
      break;
    }

    if (choice == "1") {
      PrintLessons(lessons);
    } else if (choice == "2") {
      service.SortByTeacher(lessons);
      PrintLessons(lessons);
    } else if (choice == "3") {
      std::cout << "Введите аудиторию (например A-101): ";
      std::string classroom;
      std::getline(std::cin, classroom);
      PrintLessons(service.FilterByClassroom(lessons, classroom));
    } else {
      std::cout << "Неверный пункт меню\n";
    }
  }
  return 0;
}
