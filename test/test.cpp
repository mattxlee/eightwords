#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "calendar.h"
#include "eightwords.h"
#include "face_converter.h"

#ifndef EIGHTWORDS_DATA_DIR
#define EIGHTWORDS_DATA_DIR "../data"
#endif

std::string CNStringToString(l4w::CNString const& cn_str) {
  std::stringstream ss;
  for (auto const& cn_char : cn_str) {
    ss << cn_char;
  }
  return ss.str();
}

TEST(EightWords, Calculation) {
  std::string dbPath = std::string(EIGHTWORDS_DATA_DIR) + "/calendar.db";
  l4w::Calendar calendar(dbPath);
  auto calendar_day = calendar.queryChineseDay(1980, 2, 10);

  l4w::Table8x2 table;
  auto cn_list = table.analyze(calendar_day.chinaYear, calendar_day.chinaMonth,
      calendar_day.chinaDay, 3);

  // 庚申 戊寅 癸丑 甲寅
  EXPECT_EQ(cn_list.size(), 4);
  EXPECT_EQ(CNStringToString(cn_list[0]), "庚申");
  EXPECT_EQ(CNStringToString(cn_list[1]), "戊寅");
  EXPECT_EQ(CNStringToString(cn_list[2]), "癸丑");
  EXPECT_EQ(CNStringToString(cn_list[3]), "甲寅");
}

TEST(EightWords, HourBoundaries) {
  l4w::Table8x2 table;

  // 子时覆盖 23:00 和 0:00，日干为癸，时干为壬
  auto at23 = table.analyze("庚申", "戊寅", "癸丑", 23);
  ASSERT_EQ(at23.size(), 4);
  EXPECT_EQ(CNStringToString(at23[3]), "壬子");

  auto at0 = table.analyze("庚申", "戊寅", "癸丑", 0);
  ASSERT_EQ(at0.size(), 4);
  EXPECT_EQ(CNStringToString(at0[3]), "壬子");

  // 1 点为丑时，癸日丑时为癸丑
  auto at1 = table.analyze("庚申", "戊寅", "癸丑", 1);
  ASSERT_EQ(at1.size(), 4);
  EXPECT_EQ(CNStringToString(at1[3]), "癸丑");

  // 21 点为亥时，癸日亥时为癸亥
  auto at21 = table.analyze("庚申", "戊寅", "癸丑", 21);
  ASSERT_EQ(at21.size(), 4);
  EXPECT_EQ(CNStringToString(at21[3]), "癸亥");
}

TEST(EightWords, RepeatedCalls) {
  l4w::Table8x2 table;
  auto first = table.analyze("庚申", "戊寅", "癸丑", 23);
  auto second = table.analyze("庚申", "戊寅", "癸丑", 3);

  ASSERT_EQ(second.size(), 4);
  EXPECT_EQ(CNStringToString(second[0]), "庚申");
  EXPECT_EQ(CNStringToString(second[1]), "戊寅");
  EXPECT_EQ(CNStringToString(second[2]), "癸丑");
  EXPECT_EQ(CNStringToString(second[3]), "甲寅");
}

TEST(EightWords, InvalidInput) {
  l4w::Table8x2 table;

  EXPECT_THROW(table.analyze("庚申", "戊寅", "癸丑", -1), std::out_of_range);
  EXPECT_THROW(table.analyze("庚申", "戊寅", "癸丑", 24), std::out_of_range);
  EXPECT_THROW(table.analyze("庚", "戊寅", "癸丑", 3), std::invalid_argument);
  EXPECT_THROW(table.analyze("庚申申", "戊寅", "癸丑", 3), std::invalid_argument);
  EXPECT_THROW(table.analyze("", "戊寅", "癸丑", 3), std::invalid_argument);

  EXPECT_THROW(l4w::Convertor(static_cast<l4w::face>(99), l4w::face_utf8),
      std::invalid_argument);
}
