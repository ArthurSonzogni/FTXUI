// Copyright 2022 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include <array>                      // for array
#include <cstddef>                    // for size_t
#include <ftxui/component/mouse.hpp>  // for Mouse, Mouse::Left, Mouse::Pressed, Mouse::Released
#include <ftxui/dom/direction.hpp>  // for Direction, Direction::Down, Direction::Left, Direction::Right, Direction::Up
#include <ftxui/dom/elements.hpp>   // for frame
#include <string>                   // for string, to_string

#include "ftxui/component/component.hpp"  // for Slider, Vertical, operator|=
#include "ftxui/component/component_base.hpp"     // for ComponentBase
#include "ftxui/component/component_options.hpp"  // for SliderOption
#include "ftxui/component/event.hpp"              // for Event, Event::ArrowDown
#include "ftxui/dom/node.hpp"                     // for Render
#include "ftxui/screen/color.hpp"                 // for Color
#include "ftxui/screen/screen.hpp"                // for Screen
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

Event MouseMoved(int x, int y) {
  Mouse mouse;
  mouse.button = Mouse::None;
  mouse.motion = Mouse::Moved;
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
  auto container = Container::Horizontal({button_left, slider, button_right});

  Screen screen(40, 3);
  Render(screen, container->Render());

  EXPECT_EQ(screen.at(16, 0), "");
  EXPECT_EQ(screen.at(16, 1), "[");
  EXPECT_EQ(screen.at(29, 1), "]");
  EXPECT_EQ(screen.at(16, 2), "");
}

TEST(SliderTest, LabelOption) {
  int updated = 0;
  int value = 50;
  SliderOption<int> option;
  option.label = "Value";
  option.value = &value;
  option.min = 0;
  option.max = 100;
  option.increment = 10;
  option.on_change = [&] { updated++; };
  auto slider = Slider(option);

  Screen screen(17, 1);
  Render(screen, slider->Render());

  EXPECT_EQ(screen.at(0, 0), "V");
  EXPECT_EQ(screen.at(4, 0), "e");
  EXPECT_EQ(screen.at(5, 0), "[");
  EXPECT_EQ(screen.at(16, 0), "]");

  EXPECT_FALSE(slider->OnEvent(MousePressed(0, 0)));
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 0);

  EXPECT_TRUE(slider->OnEvent(MousePressed(6, 0)));
  EXPECT_EQ(value, 0);
  EXPECT_EQ(updated, 1);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(6, 0)));

  EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
  EXPECT_EQ(value, 10);
  EXPECT_EQ(updated, 2);
}

TEST(SliderTest, LabelOptionDirectionLeft) {
  int value = 20;
  auto slider = Slider<int>({
      .label = "L",
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 5,
      .direction = Direction::Left,
  });

  Screen screen(7, 1);
  Render(screen, slider->Render());

  EXPECT_EQ(screen.at(0, 0), "L");
  EXPECT_EQ(screen.at(1, 0), "[");
  EXPECT_EQ(screen.at(6, 0), "]");

  EXPECT_TRUE(slider->OnEvent(MousePressed(2, 0)));
  EXPECT_EQ(value, 100);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(2, 0)));
  EXPECT_TRUE(slider->OnEvent(MousePressed(5, 0)));
  EXPECT_EQ(value, 0);
}

TEST(SliderTest, LabelOptionVertical) {
  int updated = 0;
  int value = 50;
  auto slider = Slider<int>({
      .label = "Vol",
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 10,
      .direction = Direction::Up,
      .on_change = [&] { updated++; },
  });

  Screen screen(3, 8);
  Render(screen, slider->Render());

  EXPECT_EQ(screen.at(0, 0), "V");
  EXPECT_EQ(screen.at(1, 0), "o");
  EXPECT_EQ(screen.at(2, 0), "l");
  EXPECT_EQ(screen.at(1, 1), "⎴");
  EXPECT_EQ(screen.at(1, 7), "⎵");

  EXPECT_FALSE(slider->OnEvent(MousePressed(1, 0)));
  EXPECT_FALSE(slider->OnEvent(MousePressed(1, 1)));
  EXPECT_FALSE(slider->OnEvent(MousePressed(1, 7)));
  EXPECT_EQ(value, 50);
  EXPECT_EQ(updated, 0);

  EXPECT_TRUE(slider->OnEvent(MousePressed(1, 2)));
  EXPECT_EQ(value, 100);
  EXPECT_EQ(updated, 1);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(1, 2)));
  EXPECT_TRUE(slider->OnEvent(MousePressed(1, 6)));
  EXPECT_EQ(value, 0);
  EXPECT_EQ(updated, 2);
  EXPECT_TRUE(slider->OnEvent(MouseReleased(1, 6)));

  EXPECT_TRUE(slider->OnEvent(Event::ArrowUp));
  EXPECT_EQ(value, 10);
  EXPECT_EQ(updated, 3);
}

TEST(SliderTest, LabeledOverloads) {
  {
    int value = 50;
    auto slider = Slider("int", &value, 0, 100, 10);
    Screen screen(7, 1);
    Render(screen, slider->Render());
    EXPECT_EQ(screen.at(0, 0), "i");
    EXPECT_EQ(screen.at(3, 0), "[");
    EXPECT_EQ(screen.at(6, 0), "]");
    EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
    EXPECT_EQ(value, 60);
  }
  {
    float value = 50.F;
    auto slider = Slider("float", &value, 0.F, 100.F, 10.F);
    Screen screen(9, 1);
    Render(screen, slider->Render());
    EXPECT_EQ(screen.at(0, 0), "f");
    EXPECT_EQ(screen.at(5, 0), "[");
    EXPECT_EQ(screen.at(8, 0), "]");
    EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
    EXPECT_FLOAT_EQ(value, 60.F);
  }
  {
    long value = 50L;
    auto slider = Slider("long", &value, 0L, 100L, 10L);
    Screen screen(8, 1);
    Render(screen, slider->Render());
    EXPECT_EQ(screen.at(0, 0), "l");
    EXPECT_EQ(screen.at(4, 0), "[");
    EXPECT_EQ(screen.at(7, 0), "]");
    EXPECT_TRUE(slider->OnEvent(Event::ArrowRight));
    EXPECT_EQ(value, 60L);
  }
}

TEST(SliderTest, EmptyLabelHasNoChrome) {
  {
    int value = 50;
    auto slider = Slider<int>({
        .value = &value,
        .min = 0,
        .max = 100,
        .increment = 10,
    });
    Screen screen(10, 1);
    Render(screen, slider->Render());
    for (int x = 0; x < 10; ++x) {
      EXPECT_NE(screen.at(x, 0), "[");
      EXPECT_NE(screen.at(x, 0), "]");
    }
    EXPECT_EQ(screen.at(0, 0), "█");
    EXPECT_EQ(screen.at(9, 0), " ");
  }
  {
    int value = 50;
    auto slider = Slider("", &value, 0, 100, 10);
    Screen screen(10, 1);
    Render(screen, slider->Render());
    for (int x = 0; x < 10; ++x) {
      EXPECT_NE(screen.at(x, 0), "[");
      EXPECT_NE(screen.at(x, 0), "]");
    }
    EXPECT_TRUE(slider->OnEvent(MousePressed(0, 0)));
    EXPECT_EQ(value, 0);
  }
}

TEST(SliderTest, HoverHighlightsLabeledSlider) {
  int value = 50;
  SliderOption<int> option;
  option.label = "S";
  option.value = &value;
  option.color_active = Color::Red;
  option.color_inactive = Color::Blue;
  auto slider = Slider(option);
  auto other = Button("other", [] {}, ButtonOption::Ascii());
  auto container = Container::Vertical({other, slider});

  Screen screen(12, 2);
  Render(screen, container->Render());
  EXPECT_EQ(screen.CellAt(5, 1).foreground_color, Color::Blue);

  EXPECT_FALSE(container->OnEvent(MouseMoved(0, 1)));
  Render(screen, container->Render());
  EXPECT_EQ(screen.CellAt(0, 1).foreground_color, Color::Red);
  EXPECT_EQ(screen.CellAt(5, 1).foreground_color, Color::Red);

  EXPECT_FALSE(container->OnEvent(MouseMoved(0, 0)));
  Render(screen, container->Render());
  EXPECT_EQ(screen.CellAt(5, 1).foreground_color, Color::Blue);
}

TEST(SliderTest, HoverHighlightsUnlabeledSlider) {
  int value = 50;
  SliderOption<int> option;
  option.value = &value;
  option.color_active = Color::Red;
  option.color_inactive = Color::Blue;
  auto slider = Slider(option);
  auto other = Button("other", [] {}, ButtonOption::Ascii());
  auto container = Container::Vertical({other, slider});

  Screen screen(12, 2);
  Render(screen, container->Render());
  EXPECT_EQ(screen.CellAt(5, 1).foreground_color, Color::Blue);

  EXPECT_FALSE(container->OnEvent(MouseMoved(5, 1)));
  Render(screen, container->Render());
  EXPECT_EQ(screen.CellAt(5, 1).foreground_color, Color::Red);

  EXPECT_FALSE(container->OnEvent(MouseMoved(0, 0)));
  Render(screen, container->Render());
  EXPECT_EQ(screen.CellAt(5, 1).foreground_color, Color::Blue);
}

TEST(SliderTest, LabelOptionUsesReferencedString) {
  std::string label = "old";
  int value = 50;
  SliderOption<int> option;
  option.label = &label;
  option.value = &value;
  auto slider = Slider(option);

  Screen screen(20, 1);
  Render(screen, slider->Render());
  EXPECT_EQ(screen.at(0, 0), "o");
  EXPECT_EQ(screen.at(2, 0), "d");
  EXPECT_EQ(screen.at(3, 0), "[");
  EXPECT_EQ(screen.at(19, 0), "]");

  label = "new label";
  Render(screen, slider->Render());
  EXPECT_EQ(screen.at(0, 0), "n");
  EXPECT_EQ(screen.at(8, 0), "l");
  EXPECT_EQ(screen.at(9, 0), "[");
  EXPECT_EQ(screen.at(19, 0), "]");

  label = "";
  Render(screen, slider->Render());
  EXPECT_EQ(screen.at(0, 0), "█");
  EXPECT_EQ(screen.at(19, 0), " ");
}

// Disabled until 1-cell gauge division-by-zero is fixed.
TEST(SliderTest, DISABLED_SingleCell) {
  int value = 50;
  auto slider = Slider<int>({
      .value = &value,
      .min = 0,
      .max = 100,
      .increment = 10,
  });
  Screen screen(1, 1);
  Render(screen, slider->Render());
  slider->OnEvent(MousePressed(0, 0));
  slider->OnEvent(MouseReleased(0, 0));
  EXPECT_GE(value, 0);
  EXPECT_LE(value, 100);
}

}  // namespace ftxui
// NOLINTEND
