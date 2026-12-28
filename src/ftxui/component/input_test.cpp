// Copyright 2023 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include <string>  // for string

#include "ftxui/component/component.hpp"       // for Input
#include "ftxui/component/component_base.hpp"  // for ComponentBase, Component
#include "ftxui/component/component_options.hpp"  // for InputOption
#include "ftxui/component/event.hpp"  // for Event, Event::ArrowRightCtrl, Event::ArrowLeftCtrl, Event::ArrowLeft, Event::ArrowRight, Event::ArrowDown, Event::ArrowUp, Event::Delete, Event::Backspace, Event::Return, Event::End, Event::Home
#include "ftxui/component/mouse.hpp"  // for Mouse, Mouse::Button, Mouse::Left, Mouse::Motion, Mouse::Pressed
#include "ftxui/dom/elements.hpp"     // for Fit
#include "ftxui/dom/node.hpp"         // for Render
#include "ftxui/screen/screen.hpp"    // for Fixed, Screen, Cell
#include "ftxui/screen/terminal.hpp"  // for GetQuirks, SetQuirks, Quirks
#include "ftxui/util/ref.hpp"         // for Ref
#include "gtest/gtest.h"  // for AssertionResult, Message, TestPartResult, EXPECT_EQ, EXPECT_TRUE, Test, EXPECT_FALSE, TEST

namespace ftxui {

TEST(InputTest, Init) {
  std::string content;
  int cursor_position = 0;
  auto option = InputOption();
  Component input = Input(&content, {
                                        .cursor_position = &cursor_position,
                                    });
  EXPECT_EQ(cursor_position, 0);
}

TEST(InputTest, Type) {
  std::string content;
  int cursor_position = 0;
  Component input = Input(&content, {
                                        .cursor_position = &cursor_position,
                                    });

  input->OnEvent(Event::Character("a"));
  EXPECT_EQ(content, "a");
  EXPECT_EQ(cursor_position, 1);

  input->OnEvent(Event::Character('b'));
  EXPECT_EQ(content, "ab");
  EXPECT_EQ(cursor_position, 2);

  input->OnEvent(Event::Return);
  EXPECT_EQ(content, "ab\n");
  EXPECT_EQ(cursor_position, 3);

  input->OnEvent(Event::Character('c'));
  EXPECT_EQ(content, "ab\nc");
  EXPECT_EQ(cursor_position, 4);

  auto document = input->Render();

  auto screen = Screen::Create(Dimension::Fixed(10), Dimension::Fixed(2));
  Render(screen, document);
  EXPECT_EQ(screen.CellAt(0, 0).character, "a");
  EXPECT_EQ(screen.CellAt(1, 0).character, "b");
  EXPECT_EQ(screen.CellAt(0, 1).character, "c");
  EXPECT_EQ(screen.CellAt(1, 1).character, " ");
}

TEST(InputTest, ArrowLeftRight) {
  std::string content = "abc测测a测\na测\n";
  int cursor_position = 0;
  Component input = Input(&content, {
                                        .cursor_position = &cursor_position,
                                    });
  EXPECT_EQ(cursor_position, 0);

  EXPECT_FALSE(input->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(cursor_position, 0);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 1);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(cursor_position, 0);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 1);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 2);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 3);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 6);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 9);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 10);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 13);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 14);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 15);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 18);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 19);

  EXPECT_FALSE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 19);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(cursor_position, 18);
}

TEST(InputTest, ArrowUpDown) {
  std::string content =
      "０\n"
      "００\n"
      "０００\n"
      "０a０\n"
      "００\n"
      "０\n"
      "";
  int cursor_position = 0;
  Component input = Input(&content, {
                                        .cursor_position = &cursor_position,
                                    });

  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 4);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 11);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 21);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 29);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 36);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 40);
  EXPECT_FALSE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 40);

  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 36);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 29);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 21);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 11);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 4);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 0);
  EXPECT_FALSE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 0);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_EQ(cursor_position, 3);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 7);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 14);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 24);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 32);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 39);
  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 40);
  EXPECT_FALSE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(cursor_position, 40);

  cursor_position = 39;
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 32);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 24);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 14);
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_EQ(cursor_position, 7);
}

TEST(InputTest, Insert) {
  std::string content;
  int cursor_position = 0;
  Component input = Input(&content, {
                                        .cursor_position = &cursor_position,
                                    });

  EXPECT_TRUE(input->OnEvent(Event::Character('a')));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));
  EXPECT_EQ(content, "abc");

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::Character('-')));
  EXPECT_EQ(content, "a-bc");

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::Character('-')));
  EXPECT_EQ(content, "a--bc");

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::Character('-')));
  EXPECT_EQ(content, "-a--bc");

  EXPECT_TRUE(input->OnEvent(Event::Character("测")));
  EXPECT_EQ(content, "-测a--bc");

  EXPECT_TRUE(input->OnEvent(Event::Character("a")));
  EXPECT_EQ(content, "-测aa--bc");

  EXPECT_TRUE(input->OnEvent(Event::Character("测")));
  EXPECT_EQ(content, "-测a测a--bc");
}

TEST(InputTest, Home) {
  std::string content;
  int cursor_position = 0;
  Component input = Input(&content, {
                                        .cursor_position = &cursor_position,
                                    });

  EXPECT_TRUE(input->OnEvent(Event::Character('a')));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));
  EXPECT_TRUE(input->OnEvent(Event::Return));
  EXPECT_TRUE(input->OnEvent(Event::Character("测")));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));
  EXPECT_EQ(content, "abc\n测bc");
  EXPECT_EQ(cursor_position, 9);

  EXPECT_TRUE(input->OnEvent(Event::Home));
  EXPECT_EQ(cursor_position, 0);

  EXPECT_TRUE(input->OnEvent(Event::Character('-')));
  EXPECT_EQ(cursor_position, 1);
  EXPECT_EQ(content, "-abc\n测bc");
}

TEST(InputTest, End) {
  std::string content;
  int cursor_position = 0;
  Component input = Input(&content, {
                                        .cursor_position = &cursor_position,
                                    });

  EXPECT_TRUE(input->OnEvent(Event::Character('a')));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));
  EXPECT_TRUE(input->OnEvent(Event::Return));
  EXPECT_TRUE(input->OnEvent(Event::Character("测")));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));
  EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(content, "abc\n测bc");
  EXPECT_EQ(cursor_position, 2);

  input->OnEvent(Event::End);
  EXPECT_EQ(cursor_position, 9);
}

TEST(InputTest, Delete) {
  std::string content;
  int cursor_position = 0;
  auto input = Input(&content, {
                                   .cursor_position = &cursor_position,
                               });

  EXPECT_TRUE(input->OnEvent(Event::Character('a')));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));
  EXPECT_TRUE(input->OnEvent(Event::Return));
  EXPECT_TRUE(input->OnEvent(Event::Character("测")));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));

  EXPECT_EQ(content, "abc\n测bc");
  EXPECT_EQ(cursor_position, 9);

  EXPECT_FALSE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "abc\n测bc");
  EXPECT_EQ(cursor_position, 9);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_EQ(content, "abc\n测bc");
  EXPECT_EQ(cursor_position, 8);

  EXPECT_TRUE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "abc\n测b");
  EXPECT_EQ(cursor_position, 8);

  EXPECT_FALSE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "abc\n测b");
  EXPECT_EQ(cursor_position, 8);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "abc\nb");
  EXPECT_EQ(cursor_position, 4);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "abcb");
  EXPECT_EQ(cursor_position, 3);

  EXPECT_TRUE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "abc");
  EXPECT_EQ(cursor_position, 3);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::Delete));
  EXPECT_TRUE(input->OnEvent(Event::Delete));
  EXPECT_TRUE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "");

  EXPECT_FALSE(input->OnEvent(Event::Delete));
  EXPECT_EQ(content, "");
}

TEST(InputTest, Backspace) {
  std::string content;
  int cursor_position = 0;
  auto input = Input(&content, {
                                   .cursor_position = &cursor_position,
                               });

  EXPECT_TRUE(input->OnEvent(Event::Character('a')));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));
  EXPECT_TRUE(input->OnEvent(Event::Return));
  EXPECT_TRUE(input->OnEvent(Event::Character("测")));
  EXPECT_TRUE(input->OnEvent(Event::Character('b')));
  EXPECT_TRUE(input->OnEvent(Event::Character('c')));

  EXPECT_EQ(content, "abc\n测bc");
  EXPECT_EQ(cursor_position, 9);

  EXPECT_TRUE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "abc\n测b");
  EXPECT_EQ(cursor_position, 8);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeft));
  EXPECT_TRUE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "abc\nb");
  EXPECT_EQ(cursor_position, 4);

  EXPECT_TRUE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "abcb");
  EXPECT_EQ(cursor_position, 3);

  EXPECT_TRUE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "abb");
  EXPECT_EQ(cursor_position, 2);

  EXPECT_TRUE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "ab");
  EXPECT_EQ(cursor_position, 1);

  EXPECT_TRUE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "b");
  EXPECT_EQ(cursor_position, 0);

  EXPECT_FALSE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "b");
  EXPECT_EQ(cursor_position, 0);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRight));
  EXPECT_TRUE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "");
  EXPECT_EQ(cursor_position, 0);

  EXPECT_FALSE(input->OnEvent(Event::Backspace));
  EXPECT_EQ(content, "");
  EXPECT_EQ(cursor_position, 0);
}

TEST(InputTest, CtrlArrow) {
  std::string content =
      "word word 测ord wo测d word\n"
      "coucou    coucou coucou\n"
      "coucou coucou coucou\n";
  int cursor_position = 1000;
  auto input = Input(&content, {
                                   .cursor_position = &cursor_position,
                               });

  // Use CTRL+Left several time
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 67);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 60);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 53);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 46);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 39);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 29);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 24);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 17);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 10);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 5);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 0);

  EXPECT_FALSE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 0);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 4);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 9);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 16);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 23);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 28);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 35);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 45);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 52);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 59);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 66);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 73);
}

TEST(InputTest, CtrlArrowLeft2) {
  std::string content = "   word  word  测ord  wo测d  word   ";
  int cursor_position = 33;
  auto input = Input(&content, {
                                   .cursor_position = &cursor_position,
                               });

  // Use CTRL+Left several time
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 31);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 23);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 15);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 9);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 3);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 0);

  EXPECT_FALSE(input->OnEvent(Event::ArrowLeftCtrl));
  EXPECT_EQ(cursor_position, 0);
}

TEST(InputTest, CtrlArrowRight) {
  std::string content =
      "word word 测ord wo测d word\n"
      "coucou dfqdsf jmlkjm";
  int cursor_position = 2;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  // Use CTRL+Left several time
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 4);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 9);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 16);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 23);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 28);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 35);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 42);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 49);

  EXPECT_FALSE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 49);
}

TEST(InputTest, CtrlArrowRightFromLastLetterOfWord) {
  std::string content = "abc def";
  int cursor_position = 0;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  // From the start of a word, or from inside it: stop at the end of the word.
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 3);

  cursor_position = 1;
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 3);

  // From the last letter of a word: stop at the end of that same word.
  cursor_position = 2;
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 3);

  // From the end of a word: jump to the end of the next one.
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 7);
}

TEST(InputTest, CtrlArrowRightSingleLetterWords) {
  std::string content = "a b";
  int cursor_position = 0;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 1);
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 3);
}

TEST(InputTest, CtrlArrowRight2) {
  std::string content = "   word  word  测ord  wo测d  word   ";
  int cursor_position = 0;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  // Use CTRL+Left several time
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 7);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 13);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 21);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 29);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 35);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 38);

  EXPECT_FALSE(input->OnEvent(Event::ArrowRightCtrl));
  EXPECT_EQ(cursor_position, 38);
}

TEST(InputTest, AltArrow) {
  std::string content =
      "word word 测ord wo测d word\n"
      "coucou    coucou coucou\n"
      "coucou coucou coucou\n";
  int cursor_position = 1000;
  auto input = Input(&content, {
                                   .cursor_position = &cursor_position,
                               });

  // Use Alt+Left several times
  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftAlt));
  EXPECT_EQ(cursor_position, 67);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftAlt));
  EXPECT_EQ(cursor_position, 60);

  EXPECT_TRUE(input->OnEvent(Event::ArrowLeftAlt));
  EXPECT_EQ(cursor_position, 53);

  // Jump all the way to beginning
  while (input->OnEvent(Event::ArrowLeftAlt)) {
  }
  EXPECT_EQ(cursor_position, 0);
  EXPECT_FALSE(input->OnEvent(Event::ArrowLeftAlt));

  // Use Alt+Right several times
  EXPECT_TRUE(input->OnEvent(Event::ArrowRightAlt));
  EXPECT_EQ(cursor_position, 4);

  EXPECT_TRUE(input->OnEvent(Event::ArrowRightAlt));
  EXPECT_EQ(cursor_position, 9);
}

TEST(InputTest, AltArrowUpDown) {
  std::string content =
      "line1\n"
      "line2\n"
      "line3\n";
  int cursor_position = 0;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::ArrowDownAlt));
  EXPECT_EQ(cursor_position, 6);

  EXPECT_TRUE(input->OnEvent(Event::ArrowDownAlt));
  EXPECT_EQ(cursor_position, 12);

  EXPECT_TRUE(input->OnEvent(Event::ArrowUpAlt));
  EXPECT_EQ(cursor_position, 6);

  EXPECT_TRUE(input->OnEvent(Event::ArrowUpAlt));
  EXPECT_EQ(cursor_position, 0);
}

TEST(InputTest, AltBackspace) {
  std::string content = "word1 word2 word3";
  int cursor_position = 17;
  int on_change_called = 0;
  auto input = Input(&content, {
                                   .on_change = [&] { on_change_called++; },
                                   .cursor_position = &cursor_position,
                               });

  // Deleting word3
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "word1 word2 ");
  EXPECT_EQ(cursor_position, 12);
  EXPECT_EQ(on_change_called, 1);

  // Deleting trailing space and word2 using AltBackspace alias
  EXPECT_TRUE(input->OnEvent(Event::AltBackspace));
  EXPECT_EQ(content, "word1 ");
  EXPECT_EQ(cursor_position, 6);
  EXPECT_EQ(on_change_called, 2);

  // Deleting trailing space and word1
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "");
  EXPECT_EQ(cursor_position, 0);
  EXPECT_EQ(on_change_called, 3);

  // Deleting when empty
  EXPECT_FALSE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "");
  EXPECT_EQ(cursor_position, 0);
  EXPECT_EQ(on_change_called, 3);
}

TEST(InputTest, AltBackspaceWhitespaceAndPunctuation) {
  std::string content = "   hello, world!   ";
  int cursor_position = (int)content.size();
  auto input = Input(&content, {.cursor_position = &cursor_position});

  // Deletes trailing spaces, '!' and "world"
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "   hello, ");
  EXPECT_EQ(cursor_position, 10);

  // Deletes ", " and "hello"
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "   ");
  EXPECT_EQ(cursor_position, 3);

  // Deletes remaining spaces
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "");
  EXPECT_EQ(cursor_position, 0);

  EXPECT_FALSE(input->OnEvent(Event::BackspaceAlt));
}

TEST(InputTest, AltBackspaceMiddleOfWord) {
  std::string content = "abcdef";
  int cursor_position = 3;  // between 'c' and 'd'
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "def");
  EXPECT_EQ(cursor_position, 0);
}

TEST(InputTest, AltBackspaceMultiline) {
  std::string content = "line1\nline2";
  int cursor_position = (int)content.size();  // after 'line2'
  auto input = Input(&content, {.cursor_position = &cursor_position});

  // Deletes word "line2" on second line without eating newline
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "line1\n");
  EXPECT_EQ(cursor_position, 6);

  // Cursor right after '\n': deletes the newline
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "line1");
  EXPECT_EQ(cursor_position, 5);

  // Deletes "line1"
  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "");
  EXPECT_EQ(cursor_position, 0);

  EXPECT_FALSE(input->OnEvent(Event::BackspaceAlt));
}

TEST(InputTest, AltBackspaceCJK) {
  std::string content = "hello 测word";
  int cursor_position = (int)content.size();
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "hello ");
  EXPECT_EQ(cursor_position, 6);

  EXPECT_TRUE(input->OnEvent(Event::BackspaceAlt));
  EXPECT_EQ(content, "");
  EXPECT_EQ(cursor_position, 0);
}

TEST(InputTest, CtrlW) {
  std::string content = "word1 word2";
  int cursor_position = (int)content.size();
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::CtrlW));
  EXPECT_EQ(content, "word1 ");
  EXPECT_EQ(cursor_position, 6);
}

TEST(InputTest, DeleteWord) {
  std::string content = "word1, word2 word3";
  int cursor_position = 0;
  int on_change_called = 0;
  auto input = Input(&content, {
                                   .on_change = [&] { on_change_called++; },
                                   .cursor_position = &cursor_position,
                               });

  // Deletes "word1".
  EXPECT_TRUE(input->OnEvent(Event::DeleteAlt));
  EXPECT_EQ(content, ", word2 word3");
  EXPECT_EQ(cursor_position, 0);
  EXPECT_EQ(on_change_called, 1);

  // Deletes ", " and "word2".
  EXPECT_TRUE(input->OnEvent(Event::DeleteCtrl));
  EXPECT_EQ(content, " word3");
  EXPECT_EQ(on_change_called, 2);

  // Deletes " word3".
  EXPECT_TRUE(input->OnEvent(Event::AltD));
  EXPECT_EQ(content, "");
  EXPECT_EQ(on_change_called, 3);

  EXPECT_FALSE(input->OnEvent(Event::DeleteAlt));
  EXPECT_EQ(on_change_called, 3);
}

TEST(InputTest, DeleteWordMiddleOfWord) {
  std::string content = "abc测def ghi";
  int cursor_position = 1;  // between 'a' and 'b'
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::DeleteAlt));
  EXPECT_EQ(content, "a ghi");
  EXPECT_EQ(cursor_position, 1);
}

TEST(InputTest, DeleteWordMultiline) {
  std::string content = "line1\nline2";
  int cursor_position = 0;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  // Deletes "line1" without eating the newline.
  EXPECT_TRUE(input->OnEvent(Event::DeleteAlt));
  EXPECT_EQ(content, "\nline2");

  // Cursor right before '\n': deletes the newline.
  EXPECT_TRUE(input->OnEvent(Event::DeleteAlt));
  EXPECT_EQ(content, "line2");
}

TEST(InputTest, CtrlU) {
  std::string content = "line1\nline2 word";
  int cursor_position = 11;  // after "line2"
  int on_change_called = 0;
  auto input = Input(&content, {
                                   .on_change = [&] { on_change_called++; },
                                   .cursor_position = &cursor_position,
                               });

  // Deletes the beginning of the line.
  EXPECT_TRUE(input->OnEvent(Event::CtrlU));
  EXPECT_EQ(content, "line1\n word");
  EXPECT_EQ(cursor_position, 6);
  EXPECT_EQ(on_change_called, 1);

  // At the beginning of the line: deletes the newline.
  EXPECT_TRUE(input->OnEvent(Event::CtrlU));
  EXPECT_EQ(content, "line1 word");
  EXPECT_EQ(cursor_position, 5);

  EXPECT_TRUE(input->OnEvent(Event::CtrlU));
  EXPECT_EQ(content, " word");
  EXPECT_EQ(cursor_position, 0);
  EXPECT_EQ(on_change_called, 3);

  EXPECT_FALSE(input->OnEvent(Event::CtrlU));
  EXPECT_EQ(on_change_called, 3);
}

TEST(InputTest, CtrlAE) {
  std::string content = "line1\nli测e2\nline3";
  int cursor_position = 8;  // after "li"
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::CtrlE));
  EXPECT_EQ(cursor_position, 13);  // before the second '\n'
  EXPECT_TRUE(input->OnEvent(Event::CtrlE));
  EXPECT_EQ(cursor_position, 13);

  EXPECT_TRUE(input->OnEvent(Event::CtrlA));
  EXPECT_EQ(cursor_position, 6);  // after the first '\n'
  EXPECT_TRUE(input->OnEvent(Event::CtrlA));
  EXPECT_EQ(cursor_position, 6);

  cursor_position = 2;
  EXPECT_TRUE(input->OnEvent(Event::CtrlA));
  EXPECT_EQ(cursor_position, 0);

  cursor_position = 16;
  EXPECT_TRUE(input->OnEvent(Event::CtrlE));
  EXPECT_EQ(cursor_position, (int)content.size());
}

TEST(InputTest, AltBF) {
  std::string content = "word1 word2";
  int cursor_position = (int)content.size();
  auto input = Input(&content, {.cursor_position = &cursor_position});

  EXPECT_TRUE(input->OnEvent(Event::AltB));
  EXPECT_EQ(cursor_position, 6);
  EXPECT_TRUE(input->OnEvent(Event::AltB));
  EXPECT_EQ(cursor_position, 0);
  EXPECT_TRUE(input->OnEvent(Event::AltF));
  EXPECT_EQ(cursor_position, 5);
}

TEST(InputTest, TypePassword) {
  std::string content;
  std::string placeholder;
  int cursor_position = 0;
  Component input = Input(&content, &placeholder,
                          {
                              .password = true,
                              .cursor_position = &cursor_position,
                          });

  input->OnEvent(Event::Character('a'));
  EXPECT_EQ(content, "a");
  EXPECT_EQ(cursor_position, 1);

  input->OnEvent(Event::Character('b'));
  EXPECT_EQ(content, "ab");
  EXPECT_EQ(cursor_position, 2);

  auto document = input->Render();
  auto screen = Screen::Create(Dimension::Fit(document));
  Render(screen, document);
  EXPECT_EQ(screen.CellAt(0, 0).character, "•");
  EXPECT_EQ(screen.CellAt(1, 0).character, "•");
}

TEST(InputTest, MouseClick) {
  std::string content;
  int cursor_position = 0;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  input->OnEvent(Event::Character("a"));
  input->OnEvent(Event::Character("b"));
  input->OnEvent(Event::Character("c"));
  input->OnEvent(Event::Character("d"));
  input->OnEvent(Event::Return);
  input->OnEvent(Event::Character("a"));
  input->OnEvent(Event::Character("b"));
  input->OnEvent(Event::Character("c"));
  input->OnEvent(Event::Character("d"));
  input->OnEvent(Event::Return);

  EXPECT_EQ(content, "abcd\nabcd\n");
  EXPECT_EQ(cursor_position, 10);

  auto render = [&] {
    auto document = input->Render();
    auto screen = Screen::Create(Dimension::Fixed(10), Dimension::Fixed(3));
    Render(screen, document);
  };
  render();
  EXPECT_EQ(cursor_position, 10);

  Mouse mouse;
  mouse.button = Mouse::Button::Left;
  mouse.motion = Mouse::Motion::Pressed;
  mouse.shift = false;
  mouse.meta = false;
  mouse.control = false;

  mouse.x = 0;
  mouse.y = 0;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 0);

  mouse.x = 2;
  mouse.y = 0;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 2);

  mouse.x = 2;
  mouse.y = 0;
  EXPECT_FALSE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 2);

  mouse.x = 1;
  mouse.y = 0;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 1);

  mouse.x = 3;
  mouse.y = 0;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 3);

  mouse.x = 4;
  mouse.y = 0;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 4);

  mouse.x = 5;
  mouse.y = 0;
  EXPECT_FALSE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 4);

  mouse.x = 5;
  mouse.y = 1;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 9);

  mouse.x = 1;
  mouse.y = 1;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 6);

  mouse.x = 4;
  mouse.y = 2;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 10);
}

TEST(InputTest, MouseClickComplex) {
  std::string content;
  int cursor_position = 0;
  auto input = Input(&content, {.cursor_position = &cursor_position});

  input->OnEvent(Event::Character("测"));
  input->OnEvent(Event::Character("试"));
  input->OnEvent(Event::Character("a⃒"));
  input->OnEvent(Event::Character("ā"));
  input->OnEvent(Event::Return);
  input->OnEvent(Event::Character("测"));
  input->OnEvent(Event::Character("试"));
  input->OnEvent(Event::Character("a⃒"));
  input->OnEvent(Event::Character("ā"));

  EXPECT_EQ(cursor_position, 27);

  auto render = [&] {
    auto document = input->Render();
    auto screen = Screen::Create(Dimension::Fixed(100), Dimension::Fixed(4));
    Render(screen, document);
  };
  render();

  Mouse mouse;
  mouse.button = Mouse::Button::Left;
  mouse.motion = Mouse::Motion::Pressed;
  mouse.shift = false;
  mouse.meta = false;
  mouse.control = false;

  mouse.x = 0;
  mouse.y = 0;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 0);

  mouse.x = 0;
  mouse.y = 1;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 14);

  mouse.x = 1;
  mouse.y = 0;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 3);

  mouse.x = 1;
  mouse.y = 1;
  EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
  render();
  EXPECT_EQ(cursor_position, 17);
}

TEST(InputTest, OnEnter) {
  std::string content;
  auto option = InputOption();
  bool on_enter_called = false;
  option.on_enter = [&] { on_enter_called = true; };
  Component input = Input(&content, option);

  EXPECT_FALSE(on_enter_called);
  EXPECT_TRUE(input->OnEvent(Event::Return));
  EXPECT_TRUE(on_enter_called);
}

TEST(InputTest, InsertMode) {
  std::string content = "abc\nefg";
  bool insert = true;
  int cursor_position = 1;
  Component input = Input({
      .content = &content,
      .insert = &insert,
      .cursor_position = &cursor_position,
  });

  EXPECT_TRUE(insert);
  EXPECT_TRUE(input->OnEvent(Event::Insert));
  EXPECT_FALSE(insert);

  EXPECT_EQ(content, "abc\nefg");
  EXPECT_TRUE(input->OnEvent(Event::Character('x')));
  EXPECT_EQ(content, "axc\nefg");
  EXPECT_TRUE(input->OnEvent(Event::Character('y')));
  EXPECT_EQ(content, "axy\nefg");
  EXPECT_TRUE(input->OnEvent(Event::Character('z')));
  EXPECT_EQ(content, "axyz\nefg");

  EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
  EXPECT_EQ(content, "axyz\nefg");
  EXPECT_TRUE(input->OnEvent(Event::Character('X')));
  EXPECT_EQ(content, "axyz\nefgX");
}

TEST(InputTest, NestedRendererCursorVisibility) {
  std::string text1 = "T1";
  std::string text2 = "T2";
  std::string text3 = "T3";
  std::string text4 = "T4";

  auto inp1 = Input(&text1, "Input 1");
  auto inp2 = Input(&text2, "Input 2");
  auto inp3 = Input(&text3, "Input 3");
  auto inp4 = Input(&text4, "Input 4");

  auto container = Container::Horizontal({
      Container::Vertical({inp1, inp2}),
      Container::Vertical({inp3, inp4}),
  });

  auto renderer = Renderer(container, [&] {
    return hbox({
        vbox({inp1->Render(), separatorEmpty(), inp2->Render()}),
        vbox({inp3->Render(), separatorEmpty(), inp4->Render()}),
    });
  });

  // Focus inp1
  inp1->TakeFocus();
  auto doc1 = renderer->Render();
  auto screen1 = Screen::Create(Dimension::Fixed(80), Dimension::Fixed(24));
  Render(screen1, doc1);
  EXPECT_NE(screen1.cursor().shape, Screen::Cursor::Hidden);

  // Focus inp3
  inp3->TakeFocus();
  auto doc3 = renderer->Render();
  auto screen3 = Screen::Create(Dimension::Fixed(80), Dimension::Fixed(24));
  Render(screen3, doc3);

  // Bug #1220: Cursor should not be hidden on the second nested component.
  EXPECT_NE(screen3.cursor().shape, Screen::Cursor::Hidden);
}

TEST(InputTest, GraphemeClusterMouseAndVerticalNavigation) {
  const auto previous_quirks = Terminal::GetQuirks();
  auto quirks = previous_quirks;
  quirks.SetGraphemeClustering(true);
  Terminal::SetQuirks(quirks);
  struct RestoreQuirks {
    Terminal::Quirks saved;
    ~RestoreQuirks() { Terminal::SetQuirks(saved); }
  } restore{previous_quirks};

  // Clicking column 2 (past a 2-cell flag cluster whose first codepoint is
  // narrow) must advance to EOF without looping forever.
  {
    std::string content = "\U0001F1EB\U0001F1F7";  // 🇫🇷 (8 bytes, 2 cells)
    int cursor_position = 0;
    auto input = Input(&content, {.cursor_position = &cursor_position});
    auto screen = Screen::Create(Dimension::Fixed(10), Dimension::Fixed(1));
    Render(screen, input->Render());

    Mouse mouse;
    mouse.button = Mouse::Left;
    mouse.motion = Mouse::Pressed;
    mouse.x = 2;
    mouse.y = 0;
    EXPECT_TRUE(input->OnEvent(Event::Mouse("", mouse)));
    EXPECT_EQ(cursor_position, static_cast<int>(content.size()));
  }

  // Vertical cursor navigation preserves the 2-cell column width of a flag:
  {
    const std::string flag = "\U0001F1EB\U0001F1F7";
    std::string content = flag + "x\n12y";
    int cursor_position = static_cast<int>(flag.size());  // at 'x' (column 2)
    auto input = Input(&content, {.cursor_position = &cursor_position});

    EXPECT_TRUE(input->OnEvent(Event::ArrowDown));
    EXPECT_EQ(content[cursor_position], 'y');

    EXPECT_TRUE(input->OnEvent(Event::ArrowUp));
    EXPECT_EQ(content[cursor_position], 'x');
  }
}

}  // namespace ftxui
