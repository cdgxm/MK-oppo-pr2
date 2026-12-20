#include "lesson_parser.h"

#include <gtest/gtest.h>

namespace academy {
namespace {

TEST(LessonParserTest, ParsesValidLine) {
  const LessonParser parser;
  const auto lesson = parser.Parse("2024.05.01 \"A-101\" \"Ivanov I.I.\"");
  EXPECT_EQ(lesson.Date(), "01.05.2024");
  EXPECT_EQ(lesson.Classroom(), "A-101");
  EXPECT_EQ(lesson.Teacher(), "Ivanov I.I.");
}

TEST(LessonParserTest, ParsesSingleDigitMonthAndDay) {
  const LessonParser parser;
  const auto lesson = parser.Parse("2024.5.1 \"B-22\" \"Petrova A.S.\"");
  EXPECT_EQ(lesson.Date(), "01.05.2024");
}

TEST(LessonParserTest, AcceptsCrlfEnding) {
  const LessonParser parser;
  EXPECT_NO_THROW(parser.Parse("2024.05.01 \"A-101\" \"Ivanov I.I.\"\r"));
}

TEST(LessonParserTest, RejectsMissingFields) {
  const LessonParser parser;
  EXPECT_THROW(parser.Parse("2024.05.01 \"A-101\""), std::runtime_error);
  EXPECT_THROW(parser.Parse("\"A-101\" \"Ivanov I.I.\""),
               std::runtime_error);
}

TEST(LessonParserTest, RejectsInvalidDateAndClassroom) {
  const LessonParser parser;
  EXPECT_THROW(parser.Parse("2023.02.29 \"A-101\" \"Ivanov I.I.\""),
               std::runtime_error);
  EXPECT_THROW(parser.Parse("2024.05.01 \"101\" \"Ivanov I.I.\""),
               std::runtime_error);
}

TEST(LessonParserTest, RejectsTrailingGarbage) {
  const LessonParser parser;
  EXPECT_THROW(
      parser.Parse("2024.05.01 \"A-101\" \"Ivanov I.I.\" extra"),
      std::runtime_error);
}

}  // namespace
}  // namespace academy
