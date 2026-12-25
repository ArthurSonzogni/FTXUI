// Copyright 2020 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#ifndef FTXUI_SCREEN_BOX_HPP
#define FTXUI_SCREEN_BOX_HPP

#include "ftxui/util/export.hpp"

namespace ftxui {

/// @brief Box is a structure that represents a rectangular area in a 2D space.
///
/// It is defined by its minimum and maximum coordinates along the x and y axes.
/// Note that the coordinates are inclusive, meaning that the box includes both
/// the minimum and maximum values.
///
/// @ingroup screen
struct FTXUI_EXPORT(SCREEN) Box {
  int x_min = 0;
  int x_max = 0;
  int y_min = 0;
  int y_max = 0;

  /// Return the overlapping intersection of two boxes.
  static auto Intersection(Box a, Box b) -> Box;
  /// Return the smallest box enclosing both `a` and `b`.
  static auto Union(Box a, Box b) -> Box;
  /// Return the inclusive width of the box, or 0 if empty.
  int Width() const;
  /// Return the inclusive height of the box, or 0 if empty.
  int Height() const;
  /// Translate the box by `(x, y)`.
  void Shift(int x, int y);
  /// Return true if `(x, y)` lies inside the box (inclusive).
  bool Contain(int x, int y) const;
  /// Return true if the box has no area (`x_min > x_max` or `y_min > y_max`).
  bool IsEmpty() const;
  bool operator==(const Box& other) const;
  bool operator!=(const Box& other) const;
};

}  // namespace ftxui

#endif  // FTXUI_SCREEN_BOX_HPP
