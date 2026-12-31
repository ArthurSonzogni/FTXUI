// Copyright 2022 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include <array>                      // for array
#include <cstddef>                    // for size_t
#include <cstdint>                    // for int8_t, uint32_t, uint8_t
#include <ftxui/component/mouse.hpp>  // for Mouse, Mouse::Left, Mouse::Pressed, Mouse::Released
#include <ftxui/dom/direction.hpp>  // for Direction, Direction::Down, Direction::Left, Direction::Right, Direction::Up
#include <ftxui/dom/elements.hpp>   // for frame
#include <string>                   // for string, to_string

#include "ftxui/component/component.hpp"  // for Slider, Vertical, operator|=
#include "ftxui/component/component_base.hpp"  // for ComponentBase
#include "ftxui/component/event.hpp"           // for Event, Event::ArrowDown
#include "ftxui/dom/node.hpp"                  // for Render
#include "ftxui/screen/screen.hpp"             // for Screen
#include "gtest/gtest.h"  // for AssertionResult, Message, TestPartResult, Test, EXPECT_EQ, EXPECT_TRUE, EXPECT_FALSE, TEST

// NOLINTBEGIN
namespace ftxui {

namespace {
Event MousePressed(int x, int y) {
  Mouse mouse;
  mouse.button = Mouse::Left;
  mouse.motion = Mouse::Pressed;
  mouse.shift = false;
  mouse.meta = false;
  mouse.control = false;
  mouse.x = x;
  mouse.y = y;
  return Event::Mouse("jjj", mouse);
}

Event MouseReleased(int x, int y) {
  Mouse mouse;
  mouse.button = Mouse::Left;
  mouse.motion = Mouse::Released;
  mouse.shift = false;
  mouse.meta = false;
  mouse.control = false;
  mouse.x = x;
  mouse.y = y;
  return Event::Mouse("jjj", mouse);
}
}  // namespace

TEST(SliderTest, Right) {
  int updated = 0;
  int value = 50;
  auto slider = Slider<int>({
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 10,
      .direction = Direction::Right,
      .on_change = [&]() { updated++; },
  });
  Screen screen(11, 1);
  Render(screen, slider->Render());
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 0);
  EXPECT_TRUE(slider->OnEvent(MousePressed(3, 0)));
  EXPECT_EQ(value, 30);
  EXPECT_EQ(updated, 1);
  EXPECT_TRUE(slider->OnEvent(MousePressed(9, 0)));
  EXPECT_EQ(value, 90);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(9, 2)));
  EXPECT_EQ(value, 90);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(5, 2)));
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 3);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(5, 2)));
  EXPECT_FALSE(slider->OnEvent(MousePressed(5, 2)));
  EXPECT_EQ(value, 50);
}

TEST(SliderTest, Left) {
  int updated = 0;
  int value = 50;
  auto slider = Slider<int>({
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 10,
      .direction = Direction::Left,
      .on_change = [&]() { updated++; },
  });
  Screen screen(11, 1);
  Render(screen, slider->Render());
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 0);
  EXPECT_TRUE(slider->OnEvent(MousePressed(3, 0)));
  EXPECT_EQ(value, 70);
  EXPECT_EQ(updated, 1);
  EXPECT_TRUE(slider->OnEvent(MousePressed(9, 0)));
  EXPECT_EQ(value, 10);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(9, 2)));
  EXPECT_EQ(value, 10);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(5, 2)));
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 3);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(5, 2)));
  EXPECT_FALSE(slider->OnEvent(MousePressed(5, 2)));
  EXPECT_EQ(value, 50);
}

TEST(SliderTest, Down) {
  int updated = 0;
  int value = 50;
  auto slider = Slider<int>({
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 10,
      .direction = Direction::Down,
      .on_change = [&]() { updated++; },
  });
  Screen screen(1, 11);
  Render(screen, slider->Render());
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 0);
  EXPECT_TRUE(slider->OnEvent(MousePressed(0, 3)));
  EXPECT_EQ(value, 30);
  EXPECT_EQ(updated, 1);
  EXPECT_TRUE(slider->OnEvent(MousePressed(0, 9)));
  EXPECT_EQ(value, 90);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(2, 9)));
  EXPECT_EQ(value, 90);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(2, 5)));
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 3);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(2, 5)));
  EXPECT_FALSE(slider->OnEvent(MousePressed(2, 5)));
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 3);
}

TEST(SliderTest, Up) {
  int updated = 0;
  int value = 50;
  auto slider = Slider<int>({
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 10,
      .direction = Direction::Up,
      .on_change = [&]() { updated++; },
  });
  Screen screen(1, 11);
  Render(screen, slider->Render());
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 0);
  EXPECT_TRUE(slider->OnEvent(MousePressed(0, 3)));
  EXPECT_EQ(value, 70);
  EXPECT_EQ(updated, 1);
  EXPECT_TRUE(slider->OnEvent(MousePressed(0, 9)));
  EXPECT_EQ(value, 10);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(2, 9)));
  EXPECT_EQ(value, 10);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MousePressed(2, 5)));
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 3);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(2, 5)));
  EXPECT_FALSE(slider->OnEvent(MousePressed(2, 5)));
  EXPECT_EQ(value, 50);
}

TEST(SliderTest, Focus) {
  static std::array<int, 10> values;
  auto container = Container::Vertical({});
  for (size_t i = 0; i < values.size(); ++i) {
    container->Add(Slider(std::to_string(i), &values[i]));
  }
  container |= frame;

  Screen screen(10, 3);

  Render(screen, container->Render());
  EXPECT_EQ(screen.at(0, 0), "0");  // Select 0
  EXPECT_EQ(screen.at(0, 1), "1");
  EXPECT_EQ(screen.at(0, 2), "2");

  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));
  Render(screen, container->Render());
  EXPECT_EQ(screen.at(0, 0), "0");
  EXPECT_EQ(screen.at(0, 1), "1");  // Select 1
  EXPECT_EQ(screen.at(0, 2), "2");

  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));
  Render(screen, container->Render());
  EXPECT_EQ(screen.at(0, 0), "1");
  EXPECT_EQ(screen.at(0, 1), "2");  // Select 2
  EXPECT_EQ(screen.at(0, 2), "3");

  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));  // Select 3
  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));  // Select 4
  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));  // Select 5
  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));  // Select 6

  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));
  Render(screen, container->Render());
  EXPECT_EQ(screen.at(0, 0), "6");
  EXPECT_EQ(screen.at(0, 1), "7");  // Select 7
  EXPECT_EQ(screen.at(0, 2), "8");

  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));
  Render(screen, container->Render());
  EXPECT_EQ(screen.at(0, 0), "7");
  EXPECT_EQ(screen.at(0, 1), "8");  // Select 8
  EXPECT_EQ(screen.at(0, 2), "9");

  EXPECT_TRUE(container->OnEvent(Event::ArrowDown));
  Render(screen, container->Render());
  EXPECT_EQ(screen.at(0, 0), "7");
  EXPECT_EQ(screen.at(0, 1), "8");
  EXPECT_EQ(screen.at(0, 2), "9");  // Select 9

  EXPECT_FALSE(container->OnEvent(Event::ArrowDown));
}

TEST(SliderTest, LabeledSliderIsOneLineHigh) {
  int value = 50;
  auto button_left = Button("button 1", [] {});
  auto slider = Slider("slider", &value, 0, 100, 1);
  auto button_right = Button("button 2", [] {});
  auto container =
      Container::Horizontal({button_left, slider, button_right});

  Screen screen(40, 3);
  Render(screen, container->Render());

  EXPECT_EQ(screen.at(16, 0), "");
  EXPECT_EQ(screen.at(16, 1), "[");
  EXPECT_EQ(screen.at(29, 1), "]");
  EXPECT_EQ(screen.at(16, 2), "");
}

// The mouse can move past both ends of the gauge while dragging.
TEST(SliderTest, DragUnsignedPastTheEnds) {
  uint32_t value = 50;
  Direction direction = Direction::Right;
  auto drag = [&](int x, int y) {
    auto slider = Slider<uint32_t>({
        .value = &value,
        .min = 10u,
        .max = 110u,
        .increment = 10u,
        .direction = direction,
    });
    Screen screen(11, 11);
    Render(screen, slider->Render());
    EXPECT_TRUE(slider->OnEvent(MousePressed(5, 5)));
    EXPECT_EQ(value, 60u);
    EXPECT_TRUE(slider->OnEvent(MousePressed(x, y)));
    return value;
  };

  direction = Direction::Right;
  EXPECT_EQ(drag(-1, 5), 10u);
  EXPECT_EQ(drag(20, 5), 110u);
  direction = Direction::Left;
  EXPECT_EQ(drag(-1, 5), 110u);
  EXPECT_EQ(drag(20, 5), 10u);
  direction = Direction::Down;
  EXPECT_EQ(drag(5, -1), 10u);
  EXPECT_EQ(drag(5, 20), 110u);
  direction = Direction::Up;
  EXPECT_EQ(drag(5, -1), 110u);
  EXPECT_EQ(drag(5, 20), 10u);
}

TEST(SliderTest, KeyboardStopsAtTheLimitsOfTheType) {
  int updated = 0;
  uint8_t value = 250;
  auto slider = Slider<uint8_t>({
      .value = &value,
      .min = uint8_t(0),
      .max = uint8_t(255),
      .increment = uint8_t(10),
      .on_change = [&]() { updated++; },
  });
  EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
  EXPECT_EQ(value, 255);
  EXPECT_FALSE(slider->OnEvent(Event::ArrowRight));
  EXPECT_EQ(value, 255);
  EXPECT_EQ(updated, 1);

  value = 15;
  EXPECT_TRUE(slider->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(value, 5);
  EXPECT_TRUE(slider->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(value, 0);
  EXPECT_FALSE(slider->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(value, 0);
  EXPECT_EQ(updated, 3);
}

TEST(SliderTest, KeyboardSignedLimits) {
  int8_t value = -120;
  auto slider = Slider<int8_t>({
      .value = &value,
      .min = int8_t(-128),
      .max = int8_t(127),
      .increment = int8_t(10),
  });
  EXPECT_TRUE(slider->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(value, -128);
  EXPECT_FALSE(slider->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
  EXPECT_EQ(value, -118);
  value = 120;
  EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
  EXPECT_EQ(value, 127);
  EXPECT_FALSE(slider->OnEvent(Event::ArrowRight));
}

TEST(SliderTest, NegativeIncrement) {
  int value = 50;
  auto slider = Slider<int>({
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = -10,
  });
  EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
  EXPECT_EQ(value, 40);
  EXPECT_TRUE(slider->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(value, 50);
}

TEST(SliderTest, MouseLargeRange) {
  int value = 0;
  auto slider = Slider<int>({
      .value = &value,
      .min = -1'000'000'000,
      .max = 1'000'000'000,
      .increment = 1,
  });
  Screen screen(11, 1);
  Render(screen, slider->Render());
  EXPECT_TRUE(slider->OnEvent(MousePressed(9, 0)));
  EXPECT_EQ(value, 800'000'000);
  EXPECT_TRUE(slider->OnEvent(MousePressed(1, 0)));
  EXPECT_EQ(value, -800'000'000);
  EXPECT_TRUE(slider->OnEvent(MousePressed(10, 0)));
  EXPECT_EQ(value, 1'000'000'000);
}

TEST(SliderTest, MouseFullRange) {
  int8_t value = 0;
  auto slider = Slider<int8_t>({
      .value = &value,
      .min = int8_t(-128),
      .max = int8_t(127),
      .increment = int8_t(1),
  });
  Screen screen(11, 1);
  Render(screen, slider->Render());
  EXPECT_TRUE(slider->OnEvent(MousePressed(0, 0)));
  EXPECT_EQ(value, -128);
  EXPECT_TRUE(slider->OnEvent(MousePressed(5, 0)));
  EXPECT_EQ(value, -1);
  EXPECT_TRUE(slider->OnEvent(MousePressed(10, 0)));
  EXPECT_EQ(value, 127);
}

TEST(SliderTest, MouseFloat) {
  float value = 0.F;
  auto slider = Slider<float>({
      .value = &value,
      .min = -1.F,
      .max = 1.F,
      .increment = 0.1F,
  });
  Screen screen(11, 1);
  Render(screen, slider->Render());
  EXPECT_TRUE(slider->OnEvent(MousePressed(8, 0)));
  EXPECT_FLOAT_EQ(value, 0.6F);
  EXPECT_TRUE(slider->OnEvent(MousePressed(-3, 0)));
  EXPECT_EQ(value, -1.F);
}

// The limits are reached exactly, despite the rounding errors.
TEST(SliderTest, DragFloatPastTheEnd) {
  float value = 0.F;
  auto slider = Slider<float>({
      .value = &value,
      .min = -2.F,
      .max = 0.1F,
      .increment = 0.1F,
      .direction = Direction::Left,
  });
  Screen screen(50, 1);
  Render(screen, slider->Render());
  EXPECT_TRUE(slider->OnEvent(MousePressed(5, 0)));
  EXPECT_TRUE(slider->OnEvent(MousePressed(60, 0)));
  EXPECT_EQ(value, -2.F);
  EXPECT_TRUE(slider->OnEvent(MousePressed(-5, 0)));
  EXPECT_EQ(value, 0.1F);
}

// There is no room to choose a value. This used to divide by zero.
TEST(SliderTest, MouseOnASingleCell) {
  int value = 50;
  auto slider = Slider<int>({
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 10,
  });
  Screen screen(1, 1);
  Render(screen, slider->Render());
  EXPECT_TRUE(slider->OnEvent(MousePressed(0, 0)));
  EXPECT_EQ(value, 50);
}

}  // namespace ftxui
// NOLINTEND
