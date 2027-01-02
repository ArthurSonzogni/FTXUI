// Copyright 2020 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include <algorithm>    // for any_of
#include <cstdint>      // for uint32_t
#include <functional>   // for function
#include <string_view>  // for string_view, u32string_view
#include <utility>      // for move
#include <vector>       // for vector

#include "ftxui/dom/elements.hpp"  // for Element, text, Elements, operator|, xflex, paragraph, paragraphAlignCenter, paragraphAlignJustify, paragraphAlignLeft, paragraphAlignRight
#include "ftxui/dom/flexbox_config.hpp"  // for FlexboxConfig, FlexboxConfig::JustifyContent, FlexboxConfig::JustifyContent::Center, FlexboxConfig::JustifyContent::FlexEnd, FlexboxConfig::JustifyContent::SpaceBetween

#include "ftxui/dom/flexbox_helper.hpp"      // for BreakBefore, Paragraph
#include "ftxui/screen/string_internal.hpp"  // for EatCodePoint, GlyphNext

namespace ftxui {

namespace {
using flexbox_helper::BreakBefore;

constexpr std::u32string_view kNoLineEnd = U"([{‘“（［｛〈《「『【〔〖";
constexpr std::u32string_view kNoLineStart =
    U")]}’”.,:;!?）］｝〉》」』】〕〗、。，．：；！？・々ー"
    U"ぁぃぅぇぉっゃゅょゎゕゖァィゥェォッャュョヮヵヶ";

// Common Han, kana and punctuation. Cell width alone would also split emoji
// and fullwidth Latin words.
bool IsCjk(char32_t c) {
  return (c >= 0x3001 && c <= 0x30FF) || (c >= 0x3400 && c <= 0x4DBF) ||
         (c >= 0x4E00 && c <= 0x9FFF) || (c >= 0xF900 && c <= 0xFAFF) ||
         (c >= 0x20000 && c <= 0x2FA1F) ||
         (c >= 0xFF01 && c <= 0xFF65 &&
          (kNoLineEnd.find(c) != kNoLineEnd.npos ||
           kNoLineStart.find(c) != kNoLineStart.npos));
}

Element ParagraphLine(std::string_view line, FlexboxConfig config) {
  Elements words;
  std::vector<BreakBefore> breaks;
  size_t start = 0;
  while (true) {
    const size_t end = line.find(' ', start);
    const auto word = line.substr(start, end - start);
    size_t first = 0;
    // Only words containing a three- or four-byte sequence can have CJK breaks.
    if (std::any_of(word.begin(), word.end(),
                    [](unsigned char c) { return c >= 0xE0; })) {
      uint32_t previous = 0;
      bool previous_cjk = false;
      for (size_t i = 0; i < word.size(); i = GlyphNext(word, i)) {
        uint32_t codepoint = 0;
        size_t next = 0;
        EatCodePoint(word, i, &next, &codepoint);
        const bool cjk = IsCjk(codepoint);
        if (cjk && breaks.empty()) {
          // All words up to this point have ordinary space separators.
          breaks.resize(words.size() + 1, BreakBefore::Gap);
        }
        if (i != 0 && (previous_cjk || cjk)) {
          words.push_back(text(word.substr(first, i - first)));
          first = i;
          const bool avoid = kNoLineEnd.find(previous) != kNoLineEnd.npos ||
                             kNoLineStart.find(codepoint) != kNoLineStart.npos;
          breaks.push_back(avoid ? BreakBefore::Avoid : BreakBefore::Allow);
        }
        previous = codepoint;
        previous_cjk = cjk;
      }
    }
    words.push_back(text(word.substr(first)));
    if (end == line.npos) {
      break;
    }
    if (!breaks.empty()) {
      breaks.push_back(BreakBefore::Gap);
    }
    start = end + 1;
  }

  if (config.justify_content == FlexboxConfig::JustifyContent::SpaceBetween) {
    // The filler absorbs the last line's extra width without forcing a new row.
    words.push_back(text("") | xflex);
    if (!breaks.empty()) {
      breaks.push_back(BreakBefore::Allow);
    }
  }
  return flexbox_helper::Paragraph(std::move(words), config, std::move(breaks));
}

Element Split(std::string_view paragraph,
              const std::function<Element(std::string_view)>& f) {
  Elements output;
  size_t start = 0;
  size_t end = paragraph.find('\n');
  while (end != std::string_view::npos) {
    output.push_back(f(paragraph.substr(start, end - start)));
    start = end + 1;
    end = paragraph.find('\n', start);
  }
  output.push_back(f(paragraph.substr(start)));
  return vbox(std::move(output));
}

}  // namespace

/// @brief Return an element drawing the paragraph on multiple lines.
/// @ingroup dom
/// @see flexbox.
Element paragraph(std::string_view the_text) {
  return paragraphAlignLeft(the_text);
}

/// @brief Return an element drawing the paragraph on multiple lines, aligned on
/// the left.
/// @ingroup dom
/// @see flexbox.
Element paragraphAlignLeft(std::string_view the_text) {
  return Split(the_text, [](std::string_view line) {
    static const auto config = FlexboxConfig().SetGap(1, 0);
    return ParagraphLine(line, config);
  });
};

/// @brief Return an element drawing the paragraph on multiple lines, aligned on
/// the right.
/// @ingroup dom
/// @see flexbox.
Element paragraphAlignRight(std::string_view the_text) {
  return Split(the_text, [](std::string_view line) {
    static const auto config = FlexboxConfig().SetGap(1, 0).Set(
        FlexboxConfig::JustifyContent::FlexEnd);
    return ParagraphLine(line, config);
  });
}

/// @brief Return an element drawing the paragraph on multiple lines, aligned on
/// the center.
/// @ingroup dom
/// @see flexbox.
Element paragraphAlignCenter(std::string_view the_text) {
  return Split(the_text, [](std::string_view line) {
    static const auto config =
        FlexboxConfig().SetGap(1, 0).Set(FlexboxConfig::JustifyContent::Center);
    return ParagraphLine(line, config);
  });
}

/// @brief Return an element drawing the paragraph on multiple lines, aligned
/// using a justified alignment.
/// the center.
/// @ingroup dom
/// @see flexbox.
Element paragraphAlignJustify(std::string_view the_text) {
  return Split(the_text, [](std::string_view line) {
    static const auto config = FlexboxConfig().SetGap(1, 0).Set(
        FlexboxConfig::JustifyContent::SpaceBetween);
    return ParagraphLine(line, config);
  });
}

}  // namespace ftxui
