#include "utility/string_utils.h"

#include <gtest/gtest.h>

TEST(Str2arrayTest, ValidInputSinglePrecision) {
  const char* str = "1.0 2.0 3.0";
  double vec[3];
  str2array(str, vec, (size_t)3);
  EXPECT_DOUBLE_EQ(vec[0], 1.0);
  EXPECT_DOUBLE_EQ(vec[1], 2.0);
  EXPECT_DOUBLE_EQ(vec[2], 3.0);
};

// https://github.com/wissem01chiha/liburdf/issues/75
TEST(Str2arrayTest, NoStackBufferOverflowTest) {
  struct {
    double vec[3];
    bool guard;
  } s = {{0.0, 0.0, 0.0}, true};
  s.guard = str2array("1.0 2.0 3.0 4.0", s.vec, (size_t)3);
  EXPECT_EQ(s.guard, false);
}

TEST(SplitTest, SimpleSplit) {
  std::string input = "1.2";
  std::vector<std::string> result;

  split(input, result, ".");

  ASSERT_EQ(result.size(), 2);
  EXPECT_EQ(result[0], "1");
  EXPECT_EQ(result[1], "2");
};
