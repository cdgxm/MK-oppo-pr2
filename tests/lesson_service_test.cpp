#include "lesson_service.h"

#include <gtest/gtest.h>

namespace academy {
namespace {

std::vector<Lesson> MakeLessons() {
  return {
      Lesson(2024, 5, 20, "C-303", "Smirnov D.V."),
      Lesson(2023, 10, 25, "A-101", "Ivanov I.I."),
      Lesson(2024, 1, 15, "B-202", "Petrova A.S."),
  };
}

TEST(LessonServiceTest, SortsByTeacher) {
  auto lessons = MakeLessons();
  const LessonService service;
  service.SortByTeacher(lessons);
  ASSERT_EQ(lessons.size(), 3U);
  EXPECT_EQ(lessons[0].Teacher(), "Ivanov I.I.");
  EXPECT_EQ(lessons[1].Teacher(), "Petrova A.S.");
  EXPECT_EQ(lessons[2].Teacher(), "Smirnov D.V.");
}

TEST(LessonServiceTest, SortsEmptyCollection) {
  std::vector<Lesson> lessons;
  const LessonService service;
  EXPECT_NO_THROW(service.SortByTeacher(lessons));
  EXPECT_TRUE(lessons.empty());
}

TEST(LessonServiceTest, FiltersByClassroom) {
  const auto lessons = MakeLessons();
  const LessonService service;
  const auto filtered = service.FilterByClassroom(lessons, "A-101");
  ASSERT_EQ(filtered.size(), 1U);
  EXPECT_EQ(filtered[0].Teacher(), "Ivanov I.I.");
}

TEST(LessonServiceTest, ReturnsEmptyResultForUnknownClassroom) {
  const auto lessons = MakeLessons();
  const LessonService service;
  EXPECT_TRUE(service.FilterByClassroom(lessons, "Z-999").empty());
}

}  // namespace
}  // namespace academy
