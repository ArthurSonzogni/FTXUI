// Copyright 2021 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include <gtest/gtest.h>
#include <string>  // for allocator

#include "ftxui/dom/elements.hpp"        // for text, flexbox
#include "ftxui/dom/flexbox_config.hpp"  // for FlexboxConfig, FlexboxConfig::Direction, FlexboxConfig::AlignContent, FlexboxConfig::JustifyContent, FlexboxConfig::Direction::Column, FlexboxConfig::AlignItems, FlexboxConfig::JustifyContent::SpaceAround, FlexboxConfig::AlignContent::Center, FlexboxConfig::AlignContent::FlexEnd, FlexboxConfig::AlignContent::SpaceAround, FlexboxConfig::AlignContent::SpaceBetween, FlexboxConfig::AlignContent::SpaceEvenly, FlexboxConfig::AlignItems::Center, FlexboxConfig::AlignItems::FlexEnd, FlexboxConfig::Direction::ColumnInversed, FlexboxConfig::Direction::Row, FlexboxConfig::Direction::RowInversed, FlexboxConfig::JustifyContent::Center, FlexboxConfig::JustifyContent::SpaceBetween
#include "ftxui/dom/node.hpp"            // for Render
#include "ftxui/dom/selection.hpp"       // for Selection
#include "ftxui/screen/screen.hpp"       // for Screen

// NOLINTBEGIN
namespace ftxui {

TEST(FlexboxTest, BasicRow) {
  auto root = flexbox(
      {
          text("aaa"),
          text("bbb"),
          text("cccc"),
          text("dddd"),
      },
      FlexboxConfig().Set(FlexboxConfig::Direction::Row));
  Screen screen(7, 4);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aaabbb \r\n"
            "cccc   \r\n"
            "dddd   \r\n"
            "       ");
}

TEST(FlexboxTest, BasicRowInversed) {
  auto root = flexbox(
      {
          text("aaa"),
          text("bbb"),
          text("cccc"),
          text("dddd"),
      },
      FlexboxConfig().Set(FlexboxConfig::Direction::RowInversed));
  Screen screen(7, 4);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            " bbbaaa\r\n"
            "   cccc\r\n"
            "   dddd\r\n"
            "       ");
}

TEST(FlexboxTest, BasicColumn) {
  auto root = flexbox(
      {
          text("aaa"),
          text("bbb"),
          text("cccc"),
          text("dddd"),
          text("e"),
      },
      FlexboxConfig().Set(FlexboxConfig::Direction::Column));

  Screen screen(8, 3);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aaa dddd\r\n"
            "bbb e   \r\n"
            "cccc    ");
}

TEST(FlexboxTest, BasicColumnInversed) {
  auto root = flexbox(
      {
          text("aaa"),
          text("bbb"),
          text("cccc"),
          text("dddd"),
          text("e"),
      },
      FlexboxConfig().Set(FlexboxConfig::Direction::ColumnInversed));

  Screen screen(8, 3);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "cccc    \r\n"
            "bbb e   \r\n"
            "aaa dddd");
}

TEST(FlexboxTest, JustifyContentCenter) {
  auto root = flexbox(
      {
          text("aaa"),
          text("bbb"),
          text("cccc"),
          text("dddd"),
          text("e"),
      },
      FlexboxConfig().Set(FlexboxConfig::JustifyContent::Center));

  Screen screen(7, 4);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aaabbb \r\n"
            " cccc  \r\n"
            " dddde \r\n"
            "       ");
}

TEST(FlexboxTest, JustifyContentSpaceBetween) {
  auto root = flexbox(
      {
          text("aaa"),
          text("bbb"),
          text("cccc"),
          text("dddd"),
          text("e"),
      },
      FlexboxConfig().Set(FlexboxConfig::JustifyContent::SpaceBetween));

  Screen screen(7, 4);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aaa bbb\r\n"
            "cccc   \r\n"
            "dddd  e\r\n"
            "       ");
}

TEST(FlexboxTest, JustifyContentSpaceAround) {
  auto root = flexbox(
      {
          text("aa"),
          text("bb"),
          text("ccc"),
          text("dddddddddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().Set(FlexboxConfig::JustifyContent::SpaceAround));

  Screen screen(15, 4);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            " aa  bb   ccc  \r\n"
            "ddddddddddddee \r\n"
            "  ff     ggg   \r\n"
            "               ");
}

TEST(FlexboxTest, JustifyContentSpaceEvenly) {
  auto root = flexbox(
      {
          text("aa"),
          text("bb"),
          text("ccc"),
          text("dddddddddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().Set(FlexboxConfig::JustifyContent::SpaceAround));

  Screen screen(15, 4);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            " aa  bb   ccc  \r\n"
            "ddddddddddddee \r\n"
            "  ff     ggg   \r\n"
            "               ");
}

TEST(FlexboxTest, AlignItemsFlexEnd) {
  auto root = flexbox(
      {
          text("aa"),
          text("bb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig()
          .Set(FlexboxConfig::Direction::Column)
          .Set(FlexboxConfig::AlignItems::FlexEnd));

  Screen screen(15, 5);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "   aa ff       \r\n"
            "   bbggg       \r\n"
            "  ccc          \r\n"
            "ddddd          \r\n"
            "   ee          ");
}

TEST(FlexboxTest, AlignItemsCenter) {
  auto root = flexbox(
      {
          text("aa"),
          text("bb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig()
          .Set(FlexboxConfig::Direction::Column)
          .Set(FlexboxConfig::AlignItems::Center));

  Screen screen(15, 5);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            " aa  ff        \r\n"
            " bb  ggg       \r\n"
            " ccc           \r\n"
            "ddddd          \r\n"
            " ee            ");
}

TEST(FlexboxTest, AlignContentFlexEnd) {
  auto root = flexbox(
      {
          text("aa"),
          text("bb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().Set(FlexboxConfig::AlignContent::FlexEnd));

  Screen screen(10, 5);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "          \r\n"
            "          \r\n"
            "aabbccc   \r\n"
            "dddddeeff \r\n"
            "ggg       ");
}

TEST(FlexboxTest, AlignContentCenter) {
  auto root = flexbox(
      {
          text("aa"),
          text("bb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().Set(FlexboxConfig::AlignContent::Center));

  Screen screen(10, 5);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "          \r\n"
            "aabbccc   \r\n"
            "dddddeeff \r\n"
            "ggg       \r\n"
            "          ");
}

TEST(FlexboxTest, AlignContentSpaceBetween) {
  auto root = flexbox(
      {
          text("aa"),
          text("bbb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().Set(FlexboxConfig::AlignContent::SpaceBetween));

  Screen screen(7, 10);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aabbb  \r\n"
            "       \r\n"
            "       \r\n"
            "ccc    \r\n"
            "       \r\n"
            "       \r\n"
            "dddddee\r\n"
            "       \r\n"
            "       \r\n"
            "ffggg  ");
}

TEST(FlexboxTest, AlignContentSpaceAround) {
  auto root = flexbox(
      {
          text("aa"),
          text("bbb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().Set(FlexboxConfig::AlignContent::SpaceAround));

  Screen screen(7, 10);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aabbb  \r\n"
            "       \r\n"
            "ccc    \r\n"
            "       \r\n"
            "       \r\n"
            "dddddee\r\n"
            "       \r\n"
            "       \r\n"
            "ffggg  \r\n"
            "       ");
}

TEST(FlexboxTest, AlignContentSpaceEvenly) {
  auto root = flexbox(
      {
          text("aa"),
          text("bbb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().Set(FlexboxConfig::AlignContent::SpaceEvenly));

  Screen screen(7, 10);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "       \r\n"
            "aabbb  \r\n"
            "       \r\n"
            "ccc    \r\n"
            "       \r\n"
            "dddddee\r\n"
            "       \r\n"
            "ffggg  \r\n"
            "       \r\n"
            "       ");
}

TEST(FlexboxTest, GapX) {
  auto root = flexbox(
      {
          text("aa"),
          text("bbb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().SetGap(1, 0));

  Screen screen(7, 10);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aa bbb \r\n"
            "ccc    \r\n"
            "ddddd  \r\n"
            "ee ff  \r\n"
            "ggg    \r\n"
            "       \r\n"
            "       \r\n"
            "       \r\n"
            "       \r\n"
            "       ");
}

TEST(FlexboxTest, GapX2) {
  auto root = flexbox(
      {
          text("aa"),
          text("bbb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().SetGap(2, 0));

  Screen screen(7, 10);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aa  bbb\r\n"
            "ccc    \r\n"
            "ddddd  \r\n"
            "ee  ff \r\n"
            "ggg    \r\n"
            "       \r\n"
            "       \r\n"
            "       \r\n"
            "       \r\n"
            "       ");
}

TEST(FlexboxTest, GapY) {
  auto root = flexbox(
      {
          text("aa"),
          text("bbb"),
          text("ccc"),
          text("ddddd"),
          text("ee"),
          text("ff"),
          text("ggg"),
      },
      FlexboxConfig().SetGap(0, 1));

  Screen screen(7, 10);
  Render(screen, root);
  EXPECT_EQ(screen.ToString(),
            "aabbb  \r\n"
            "       \r\n"
            "ccc    \r\n"
            "       \r\n"
            "dddddee\r\n"
            "       \r\n"
            "ffggg  \r\n"
            "       \r\n"
            "       \r\n"
            "       ");
}

TEST(ParagraphTest, IdeographsAndMixedWords) {
  Screen screen(8, 2);
  Render(screen, paragraph("甲乙丙丁戊己庚辛"));
  EXPECT_EQ(screen.ToString(), "甲乙丙丁\r\n戊己庚辛");

  Screen mixed(6, 3);
  Render(mixed, paragraph("甲乙ABC文 e\u0301本"));
  EXPECT_EQ(mixed.ToString(), "甲乙  \r\nABC文 \r\ne\u0301本   ");
}

TEST(ParagraphTest, KeepPunctuationAndSmallKanaWithTheirNeighbors) {
  Screen screen(4, 9);
  Render(screen, paragraph("甲乙，丙\n甲（乙丙\nあきゃう"));
  EXPECT_EQ(screen.ToString(),
            "甲  \r\n乙，\r\n丙  \r\n"
            "甲  \r\n（乙\r\n丙  \r\n"
            "あ  \r\nきゃ\r\nう  ");
}

TEST(ParagraphTest, RelaxProhibitionsOnNarrowLines) {
  Screen screen(2, 4);
  Render(screen, paragraph("（か\u3099），"));
  EXPECT_EQ(screen.ToString(), "（\r\nか\u3099\r\n）\r\n，");
}

TEST(ParagraphTest, QuotesAndJustification) {
  Screen screen(7, 4);
  Render(screen, paragraphAlignJustify("甲乙，丙\n甲乙丙“丁”"));
  EXPECT_EQ(screen.ToString(), "甲 乙，\r\n丙     \r\n甲乙 丙\r\n“丁”   ");
}

TEST(ParagraphTest, SpacesAndExplicitLines) {
  Screen screen(6, 6);
  Render(screen, paragraph("甲  乙\n\nA  B\n甲乙 丙丁\n末"));
  EXPECT_EQ(screen.ToString(),
            "甲  乙\r\n      \r\nA  B  \r\n甲乙  \r\n丙丁  \r\n末    ");
}

TEST(ParagraphTest, Alignment) {
  Screen screen(5, 8);
  Render(
      screen,
      vbox({paragraphAlignLeft("甲乙丙"), paragraphAlignRight("甲乙丙"),
            paragraphAlignCenter("甲乙丙"), paragraphAlignJustify("甲乙丙")}));
  EXPECT_EQ(screen.ToString(),
            "甲乙 \r\n丙   \r\n"
            " 甲乙\r\n   丙\r\n"
            "甲乙 \r\n 丙  \r\n"
            "甲 乙\r\n丙   ");
}

TEST(ParagraphTest, ReflowInsideVBox) {
  auto document = vbox({paragraphAlignJustify("甲乙丙丁"), text("end")});
  for (int width : {8, 4, 8}) {
    Screen screen(width, 3);
    Render(screen, document);
    EXPECT_EQ(screen.ToString(), width == 8 ? "甲乙丙丁\r\nend     \r\n        "
                                            : "甲乙\r\n丙丁\r\nend ");
  }

  Screen narrow(2, 2);
  Render(narrow, vbox({paragraphAlignJustify("字"), text("ok")}));
  EXPECT_EQ(narrow.ToString(), "字\r\nok");
}

TEST(ParagraphTest, SelectionPreservesMixedSpacing) {
  auto element = paragraph("甲乙  ABC丙丁");
  Screen screen(11, 2);
  Selection selection(0, 0, 10, 1);
  Render(screen, element.get(), selection);
  EXPECT_EQ(selection.GetParts(), "甲乙  ABC丙\n丁");
}

TEST(ParagraphTest, SelectionAndHeightFollowWideScreens) {
  std::string prefix;
  for (int i = 0; i < 3000; ++i) {
    prefix += "甲";
  }
  auto line = paragraph(prefix + "A");
  auto document = vbox({line, text("#")});
  for (int width : {6001, 6000, 6001}) {
    const int last_row = width == 6000 ? 1 : 0;
    Screen screen(width, 3);
    Selection selection(0, 0, width - 1, last_row);
    Render(screen, document.get(), selection);

    EXPECT_EQ(line->requirement().min_y, last_row + 1);
    EXPECT_EQ(screen.CellAt(6000 % width, last_row).character, "A");
    EXPECT_EQ(screen.CellAt(0, last_row + 1).character, "#");
    EXPECT_EQ(selection.GetParts(), prefix + (last_row == 0 ? "A" : "\nA"));
  }
}

TEST(ParagraphTest, FitUsesTheRenderedWidth) {
  auto document = paragraph("甲 乙乙 丙") | size(WIDTH, EQUAL, 4);
  const auto fit = Dimension::Fit(document);
  ASSERT_EQ(fit.dimx, 4);
  ASSERT_EQ(fit.dimy, 3);
  Screen screen(fit.dimx, fit.dimy);
  Render(screen, document);
  EXPECT_EQ(screen.ToString(), "甲  \r\n乙乙\r\n丙  ");

  auto narrow = paragraph("甲乙丙") | size(WIDTH, EQUAL, 3);
  EXPECT_EQ(Dimension::Fit(narrow).dimy, 3);
}

TEST(ParagraphTest, SelectAfterColumnGrows) {
  auto document = hbox({paragraphAlignJustify("乙  甲") | xflex, text("/"),
                        paragraphAlignJustify("Z BC") | xflex});
  Screen screen(8, 4);
  Selection all(0, 0, 7, 3);
  Render(screen, document.get(), all);
  EXPECT_EQ(screen.CellAt(6, 0).character, "B");
  EXPECT_EQ(screen.CellAt(7, 0).character, "C");
  EXPECT_NE(all.GetParts().find("BC"), std::string::npos);

  Selection backwards(7, 3, 0, 0);
  Render(screen, document.get(), backwards);
  EXPECT_EQ(backwards.GetParts(), all.GetParts());

  Selection word(6, 0, 7, 0);
  Render(screen, document.get(), word);
  EXPECT_EQ(word.GetParts(), "BC");
}

TEST(ParagraphTest, SpacedWordsShareWidthWithNeighbor) {
  auto document = hbox(
      {paragraph("丙丁 丙丁") | xflex, text("/"), paragraph("AB") | xflex});
  Screen screen(9, 2);
  Render(screen, document);
  EXPECT_EQ(screen.ToString(), "丙丁 /AB \r\n丙丁     ");

  auto repeated =
      hbox({paragraph("甲  乙乙") | xflex, text("/"), paragraph("AB") | xflex});
  Screen narrow(8, 2);
  Render(narrow, repeated);
  EXPECT_EQ(narrow.ToString(), "甲   /AB\r\n乙乙    ");
}

TEST(ParagraphTest, FitPreservesJustifiedColumns) {
  auto document = hbox({paragraphAlignJustify("AA AA") | xflex, text("/"),
                        paragraphAlignJustify("AB") | xflex}) |
                  size(WIDTH, LESS_THAN, 6);
  auto screen = Screen::Create(Dimension::Fit(document));
  Render(screen, document);
  EXPECT_EQ(screen.ToString(), "AA /AB\r\nAA    ");
}

TEST(ParagraphTest, FitReflowsBothColumns) {
  auto document = hbox({paragraph("Z BC") | xflex, text("/"),
                        paragraph("甲 乙乙") | xflex}) |
                  size(WIDTH, LESS_THAN, 8);
  const auto fit = Dimension::Fit(document);
  Screen screen(fit.dimx, fit.dimy);
  Selection selection(fit.dimx - 1, fit.dimy - 1, 0, 0);
  Render(screen, document.get(), selection);
  EXPECT_EQ(selection.GetParts(), "Z\nBC\n/甲\n乙乙");
  EXPECT_EQ(screen.CellAt(fit.dimx - 2, 1).character, "乙");

  auto narrow =
      hbox({paragraph("AB") | xflex, text("/"), paragraph("甲 乙乙") | xflex}) |
      size(WIDTH, LESS_THAN, 6);
  auto canvas = Screen::Create(Dimension::Fit(narrow));
  Selection all(0, 0, canvas.dimx() - 1, canvas.dimy() - 1);
  Render(canvas, narrow.get(), all);
  EXPECT_EQ(canvas.CellAt(1, 0).character, "B");
  EXPECT_NE(all.GetParts().find("AB"), std::string::npos);
}

TEST(ParagraphTest, JustifiedColumnReservesAWideGlyph) {
  auto document = hbox({paragraphAlignJustify("XYZ") | xflex, text("/"),
                        paragraphAlignJustify("甲") | xflex});
  Screen screen(6, 2);
  Render(screen, document);
  EXPECT_EQ(screen.ToString(), "XYZ/甲\r\n      ");
}

TEST(ParagraphTest, HiddenColumnDoesNotAddRows) {
  auto document =
      vbox({hbox({paragraph("甲乙") | xflex, text("AB")}), text("#")});
  Screen screen(2, 2);
  Selection selection(0, 0, 1, 1);
  Render(screen, document.get(), selection);
  EXPECT_EQ(document->requirement().min_y, 2);
  EXPECT_EQ(screen.CellAt(0, 1).character, "#");
  EXPECT_EQ(selection.GetParts(), "AB\n#");
}

TEST(ParagraphTest, FitKeepsWholeWordsInJustifiedColumns) {
  auto document = hbox({paragraphAlignJustify("Done") | xflex, text("/"),
                        paragraphAlignJustify("甲 乙") | xflex}) |
                  size(WIDTH, LESS_THAN, 8);
  auto screen = Screen::Create(Dimension::Fit(document));
  Render(screen, document);
  EXPECT_EQ(screen.ToString(), "Done/甲 \r\n     乙 ");

  Selection last(3, 0, 3, 0);
  Render(screen, document.get(), last);
  EXPECT_EQ(last.GetParts(), "e");
}

TEST(ParagraphTest, FitRespectsColumnWeights) {
  auto document =
      hbox({paragraphAlignJustify("ZA BC") | xflex_factor(2, 2), text("/"),
            paragraphAlignJustify("甲乙 丙丁") | xflex}) |
      size(WIDTH, LESS_THAN, 8);
  auto screen = Screen::Create(Dimension::Fit(document));
  ASSERT_EQ(screen.dimx(), 8);
  Selection all(0, 0, screen.dimx() - 1, screen.dimy() - 1);
  Render(screen, document.get(), all);
  EXPECT_EQ(screen.CellAt(1, 0).character, "A");
  EXPECT_EQ(screen.CellAt(1, 1).character, "C");
  EXPECT_EQ(all.GetParts().find("ZA\nBC"), 0U);
}

TEST(ParagraphTest, WeightedColumnFitsWideGlyphs) {
  auto document = hbox({paragraphAlignJustify("ZA BC") | xflex, text("/"),
                        paragraphAlignJustify("甲 乙") | xflex_factor(2, 2)});
  Screen screen(7, 2);
  Render(screen, document);
  EXPECT_EQ(screen.ToString(), "ZA /甲 \r\nBC  乙 ");
  Selection wide(4, 0, 5, 0);
  Render(screen, document.get(), wide);
  EXPECT_EQ(wide.GetParts(), "甲");
}

TEST(ParagraphTest, SingleCellKeepsWordClipping) {
  Screen screen(1, 3);
  Render(screen, paragraph("A甲乙"));
  EXPECT_EQ(screen.ToString(), "A\r\n \r\n ");
}

TEST(FlexboxTest, Focus) {
  auto document = vbox({
                      paragraph("0 -"),
                      paragraph("1 -"),
                      paragraph("2 -"),
                      paragraph("3 -"),
                      paragraph("4 -"),
                      paragraph("5 -"),
                      paragraph("6 -"),
                      paragraph("7 -") | focus,
                      paragraph("8 -"),
                      paragraph("9 -"),
                  }) |
                  yframe | flex;

  Screen screen(1, 3);
  Render(screen, document);
  EXPECT_EQ(screen.ToString(),
            "-\r\n"
            "7\r\n"
            "-");
}

}  // namespace ftxui
// NOLINTEND
