// Copyright 2020 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#ifndef FTXUI_DOM_FLEXBOX_HELPER_HPP
#define FTXUI_DOM_FLEXBOX_HELPER_HPP

#include <vector>
#include "ftxui/dom/flexbox_config.hpp"
#include "ftxui/dom/node.hpp"

namespace ftxui::flexbox_helper {

// Paragraphs can also wrap without a space, or avoid breaking at punctuation.
enum class BreakBefore { Gap, Allow, Avoid };

Element Paragraph(Elements children,
                  FlexboxConfig config,
                  std::vector<BreakBefore> breaks);

// A block is a rectangle in the flexbox.
struct Block {
  // Input:
  int min_size_x = 0;
  int min_size_y = 0;
  int flex_grow_x = 0;
  int flex_grow_y = 0;
  int flex_shrink_x = 0;
  int flex_shrink_y = 0;
  BreakBefore break_before = BreakBefore::Gap;

  // Output:
  int gap = 0;
  int line{};
  int line_position{};
  int x = 0;
  int y = 0;
  int dim_x = 0;
  int dim_y = 0;
  bool overflow = false;
};

// A line is a row of blocks.
struct Line {
  std::vector<Block*> blocks;
  int x = 0;
  int y = 0;
  int dim_x = 0;
  int dim_y = 0;
};

struct Global {
  std::vector<Block> blocks;
  std::vector<Line> lines;
  FlexboxConfig config;
  int size_x;
  int size_y;
};

void Compute(Global& global);

}  // namespace ftxui::flexbox_helper

#endif /* end of include guard: FTXUI_DOM_FLEXBOX_HELPER_HPP*/
