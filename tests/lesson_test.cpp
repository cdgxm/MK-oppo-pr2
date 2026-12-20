#include "lesson.h"

#include <gtest/gtest.h>

namespace academy {
namespace {

TEST(LessonTest, CreatesValidLesson) {
  const Lesson lesson(2024, 2, 29, "A-101", "Ivanov I.I.");
  EXPECT_EQ(lesson.Date(), "29.02.2024");
  EXPECT_EQ(lesson.Classroom(), "A-101");
  EXPECT_EQ(lesson.Teacher(), "Ivanov I.I.");
}

TEST(LessonTest, RejectsNonexistentDate) {
  EXPECT_THROW(Lesson(2023, 2, 29, "A-101", "Ivanov I.I."),
               std::invalid_argument);
  EXPECT_THROW(Lesson(2024, 13, 10, "A-101", "Ivanov I.I."),
               std::invalid_argument);
}

TEST(LessonTest, RejectsInvalidClassroom) {
  EXPECT_THROW(Lesson(2024, 5, 10, "101", "Ivanov I.I."),
               std::invalid_argument);
  EXPECT_THROW(Lesson(2024, 5, 10, "ROOM-1000", "Ivanov I.I."),
               std::invalid_argument);
}

TEST(LessonTest, RejectsBlankTeacher) {
  EXPECT_THROW(Lesson(2024, 5, 10, "A-101", "   "),
               std::invalid_argument);
}

}  // namespace
}  // namespace academy
