// Copyright 2026 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include "ftxui/screen/box.hpp"

#include <gtest/gtest.h>

namespace ftxui {

TEST(BoxTest, WidthAndHeightDefault) {
  Box box;
  EXPECT_FALSE(box.IsEmpty());
  EXPECT_EQ(box.Width(), 1);
  EXPECT_EQ(box.Height(), 1);
}

TEST(BoxTest, WidthAndHeightStandard) {
  Box box{1, 5, 2, 10};
  EXPECT_FALSE(box.IsEmpty());
  EXPECT_EQ(box.Width(), 5);
  EXPECT_EQ(box.Height(), 9);
}

TEST(BoxTest, WidthAndHeightNegativeCoordinates) {
  Box box{-3, 2, -5, -1};
  EXPECT_FALSE(box.IsEmpty());
  EXPECT_EQ(box.Width(), 6);
  EXPECT_EQ(box.Height(), 5);
}

TEST(BoxTest, WidthAndHeightEmpty) {
  Box empty{5, 2, 10, 3};
  EXPECT_TRUE(empty.IsEmpty());
  EXPECT_EQ(empty.Width(), 0);
  EXPECT_EQ(empty.Height(), 0);

  Box disjoint = Box::Intersection({0, 2, 0, 2}, {5, 8, 5, 8});
  EXPECT_TRUE(disjoint.IsEmpty());
  EXPECT_EQ(disjoint.Width(), 0);
  EXPECT_EQ(disjoint.Height(), 0);
}

}  // namespace ftxui
