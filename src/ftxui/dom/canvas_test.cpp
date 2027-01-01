// Copyright 2022 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include <gtest/gtest.h>
#include <cstdint>  // for uint32_t
#include <string>   // for allocator, string

#include "ftxui/dom/canvas.hpp"    // for Canvas
#include "ftxui/dom/elements.hpp"  // for canvas
#include "ftxui/dom/node.hpp"      // for Render
#include "ftxui/screen/color.hpp"  // for Color, Color::Black, Color::Blue, Color::Red, Color::White, Color::Yellow, Color::Cyan, Color::Green
#include "ftxui/screen/screen.hpp"    // for Screen
#include "ftxui/screen/terminal.hpp"  // for SetColorSupport, Color, TrueColor

// NOLINTBEGIN
namespace ftxui {

namespace {
uint32_t Hash(const std::string s) {
  uint32_t hash = 0;
  for (uint8_t c : s) {
    hash += c;
    hash *= 7;
  }
  return hash;
}
}  // namespace

TEST(CanvasTest, GoldPoint) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  auto element = canvas([](Canvas& c) {  //
    c.DrawPoint(3, 3, 1);
    c.DrawPointToggle(2, 8);
    c.DrawPointToggle(2, 8);
    c.DrawPointToggle(2, 8);
    c.DrawPointLine(3, 7, 10, 19);
    c.DrawPointCircle(10, 5, 3);
    c.DrawPointCircleFilled(20, 5, 3);
    c.DrawPointEllipse(10, 10, 5, 2);
    c.DrawPointEllipseFilled(10, 20, 5, 2);
  });
  Screen screen(30, 10);
  Render(screen, element);
  EXPECT_EQ(Hash(screen.ToString()), 2085952774U) << screen.ToString();
}

TEST(CanvasTest, GoldPointColor) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  auto element = canvas([](Canvas& c) {  //
    c.DrawPoint(3, 3, 1, Color::Red);
    c.DrawPointLine(3, 7, 10, 19, Color::Blue);
    c.DrawPointCircle(10, 5, 3, Color::Yellow);
    c.DrawPointCircleFilled(20, 5, 3, Color::White);
    c.DrawPointEllipse(10, 10, 5, 2, Color::Black);
    c.DrawPointEllipseFilled(10, 20, 5, 2, Color::Cyan);
  });
  Screen screen(30, 10);
  Render(screen, element);
  EXPECT_EQ(Hash(screen.ToString()), 2295070594U) << screen.ToString();
}

TEST(CanvasTest, GoldBlock) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  auto element = canvas([](Canvas& c) {  //
    c.DrawBlock(3, 3, 1);
    c.DrawBlockToggle(2, 8);
    c.DrawBlockToggle(2, 8);
    c.DrawBlockToggle(2, 8);
    c.DrawBlockLine(3, 7, 10, 19);
    c.DrawBlockCircle(10, 5, 3);
    c.DrawBlockCircleFilled(20, 5, 3);
    c.DrawBlockEllipse(10, 10, 5, 2);
    c.DrawBlockEllipseFilled(10, 20, 5, 2);
  });
  Screen screen(30, 10);
  Render(screen, element);
  EXPECT_EQ(Hash(screen.ToString()), 2625314979U) << screen.ToString();
}

TEST(CanvasTest, GoldBlockColor) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  auto element = canvas([](Canvas& c) {  //
    c.DrawBlock(3, 3, 1, Color::Red);
    c.DrawBlockLine(3, 7, 10, 19, Color::Green);
    c.DrawBlockCircle(10, 5, 3, Color::Blue);
    c.DrawBlockCircleFilled(20, 5, 3, Color::Yellow);
    c.DrawBlockEllipse(10, 10, 5, 2, Color::White);
    c.DrawBlockEllipseFilled(10, 20, 5, 2, Color::Black);
  });
  Screen screen(30, 10);
  Render(screen, element);
  EXPECT_EQ(Hash(screen.ToString()), 8392696U) << screen.ToString();
}

TEST(CanvasTest, GoldText) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  Canvas c(10, 10);
  c.DrawText(0, 0, "test");
  c.DrawText(0, 5, "test");
  c.DrawText(0, 10, "test");
  auto element = canvas(c);
  Screen screen(30, 10);
  Render(screen, element);
  EXPECT_EQ(Hash(screen.ToString()), 1074960375u);
}

// Regression test: negative/zero Canvas dimensions do not crash.
TEST(CanvasTest, NegativeAndZeroDimensions) {
  EXPECT_NO_THROW({
    Canvas c(-10, 20);
    EXPECT_EQ(c.width(), 0);
    EXPECT_EQ(c.height(), 20);
  });
  EXPECT_NO_THROW({
    Canvas c(20, -10);
    EXPECT_EQ(c.width(), 20);
    EXPECT_EQ(c.height(), 0);
  });
  EXPECT_NO_THROW({
    Canvas c(0, 0);
    EXPECT_EQ(c.width(), 0);
    EXPECT_EQ(c.height(), 0);
  });
}

TEST(CanvasTest, TransparentBackgroundInDbox) {
  Canvas c(10, 8);
  c.DrawText(2, 0, "X");

  auto element = dbox({
      vbox({
          text("abcde"),
          text("12345"),
      }),
      canvas(c),
  });
  Screen screen(5, 2);
  Render(screen, element);
  EXPECT_EQ(screen.ToString(), "aXcde\r\n12345");
}

TEST(CanvasTest, ClearUnderRestoresOpaqueBackground) {
  Canvas c(10, 8);
  c.DrawText(2, 0, "X");

  auto element = dbox({
      vbox({
          text("abcde"),
          text("12345"),
      }),
      canvas(c) | clear_under,
  });
  Screen screen(5, 2);
  Render(screen, element);
  EXPECT_EQ(screen.ToString(), " X   \r\n     ");
}

TEST(CanvasTest, TransparentBackgroundClipped) {
  Canvas c(10, 8);
  c.DrawText(0, 0, "A");
  c.DrawText(6, 4, "B");  // Outside 2x1 screen box.

  auto element = dbox({
      text("xy"),
      canvas(c),
  });
  Screen screen(2, 1);
  Render(screen, element);
  EXPECT_EQ(screen.ToString(), "Ay");
}

TEST(CanvasTest, DrawBlockOffAndToggleQuadrants) {
  // The top-right and bottom-left quadrants must be the same ones
  // DrawBlockOn draws, not each other's.
  {
    Canvas c(4, 8);
    c.DrawBlockOn(1, 0);  // Top-right.
    EXPECT_EQ(c.GetCell(0, 0).character, "▝");
    c.DrawBlockOff(1, 0);
    EXPECT_EQ(c.GetCell(0, 0).character, " ");
  }
  {
    Canvas c(4, 8);
    c.DrawBlockOn(0, 2);  // Bottom-left.
    EXPECT_EQ(c.GetCell(0, 0).character, "▖");
    c.DrawBlockOff(0, 2);
    EXPECT_EQ(c.GetCell(0, 0).character, " ");
  }
  {
    Canvas c(4, 8);
    c.DrawBlockToggle(1, 0);
    EXPECT_EQ(c.GetCell(0, 0).character, "▝");
    c.DrawBlockToggle(1, 0);
    EXPECT_EQ(c.GetCell(0, 0).character, " ");
    c.DrawBlockToggle(0, 2);
    EXPECT_EQ(c.GetCell(0, 0).character, "▖");
    c.DrawBlockToggle(0, 2);
    EXPECT_EQ(c.GetCell(0, 0).character, " ");
  }
}

TEST(CanvasTest, NarrowFilledEllipse) {
  // The tips of a narrow ellipse must be filled, not only its middle.
  for (const int radius_x : {0, 1}) {
    Canvas points(6, 40);
    points.DrawPointEllipseFilled(2, 20, radius_x, 16);
    Canvas blocks(6, 40);
    blocks.DrawBlockEllipseFilled(2, 20, radius_x, 16);
    for (int y = 1; y < 9; ++y) {
      EXPECT_NE(points.GetCell(1, y).character, Cell().character);
      EXPECT_NE(blocks.GetCell(1, y).character, Cell().character);
    }
  }
}

}  // namespace ftxui
// NOLINTEND
