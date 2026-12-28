// Copyright 2020 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
//
// Content of this file was created thanks to:
// -
// https://www.unicode.org/Public/UCD/latest/ucd/auxiliary/WordBreakProperty.txt
// - Markus Kuhn -- 2007-05-26 (Unicode 5.0)
//   http://www.cl.cam.ac.uk/~mgk25/ucs/wcwidth.c
// Thanks you!

#include "ftxui/screen/string.hpp"

#include <array>        // for array
#include <cstddef>      // for size_t
#include <cstdint>      // for uint32_t, uint8_t, uint16_t, int32_t
#include <string>       // for string, basic_string, wstring
#include <string_view>  // for string_view
#include <tuple>        // for _Swallow_assign, ignore
#include <vector>

#include "ftxui/screen/deprecated.hpp"       // for wchar_width, wstring_width
#include "ftxui/screen/string_internal.hpp"  // for WordBreakProperty, EatCodePoint, CodepointToWordBreakProperty, GlyphCount, GlyphIterate, GlyphNext, GlyphPrevious, IsCombining, IsControl, IsFullWidth, Utf8ToWordBreakProperty

namespace {

struct Interval {
  uint32_t first;
  uint32_t last;
};

using WBP = ftxui::WordBreakProperty;
struct WordBreakPropertyInterval {
  uint32_t first;
  uint32_t last;
  WBP property;
};

// g_full_width_characters and g_word_break_intervals, generated from the
// Unicode Character Database by tools/gen_unicode_tables.py.
#include "ftxui/screen/string_unicode_tables.ipp"

// Construct table of just WBP::Extend character intervals
constexpr auto g_extend_characters{[]() constexpr {
  // Compute number of extend character intervals
  constexpr size_t size = []() constexpr {
    size_t count = 0;
    for (auto interval : g_word_break_intervals) {
      if (interval.property == WBP::Extend) {
        count++;
      }
    }
    return count;
  }();

  // Create array of extend character intervals
  std::array<Interval, size> result{};
  size_t index = 0;
  for (auto interval : g_word_break_intervals) {
    if (interval.property == WBP::Extend) {
      result[index++] = {interval.first, interval.last};  // NOLINT
    }
  }
  return result;
}()};

// Characters terminals draw without moving the cursor, despite not being
// WBP::Extend: invisible format characters, plus the vowels and the trailing
// consonants of decomposed Hangul syllables. The latter are drawn in the two
// cells of their leading consonant.
constexpr std::array<Interval, 12> g_zero_width_characters = {{
    {0x0061c, 0x0061c},  // Arabic letter mark
    {0x01160, 0x011ff},  // Hangul Jamo vowels and trailing consonants
    {0x0180e, 0x0180e},  // Mongolian vowel separator
    {0x0200b, 0x0200b},  // Zero width space
    {0x0200d, 0x0200f},  // Zero width joiner, directional marks
    {0x0202a, 0x0202e},  // Directional embeddings and overrides
    {0x02060, 0x0206f},  // Word joiner, invisible operators, isolates
    {0x0d7b0, 0x0d7ff},  // Hangul Jamo Extended-B
    {0x0feff, 0x0feff},  // Zero width no-break space (byte order mark)
    {0x1bca0, 0x1bca3},  // Shorthand format controls
    {0x1d173, 0x1d17a},  // Musical symbol format controls
    {0xe0001, 0xe0001},  // Language tag
}};

// Find a codepoint inside a sorted list of Interval.
template <size_t N>
bool Bisearch(uint32_t ucs, const std::array<Interval, N>& table) {
  if (ucs < table.front().first || ucs > table.back().last) {  // NOLINT
    return false;
  }

  int min = 0;
  int max = N - 1;
  while (max >= min) {
    const int mid = (min + max) / 2;
    if (ucs > table[mid].last) {  // NOLINT
      min = mid + 1;
    } else if (ucs < table[mid].first) {  // NOLINT
      max = mid - 1;
    } else {
      return true;
    }
  }

  return false;
}

// Find a value inside a sorted list of Interval + property.
template <class C, size_t N>
bool Bisearch(uint32_t ucs, const std::array<C, N>& table, C* out) {
  if (ucs < table.front().first || ucs > table.back().last) {  // NOLINT
    return false;
  }

  int min = 0;
  int max = N - 1;
  while (max >= min) {
    const int mid = (min + max) / 2;
    if (ucs > table[mid].last) {  // NOLINT
      min = mid + 1;
    } else if (ucs < table[mid].first) {  // NOLINT
      max = mid - 1;
    } else {
      *out = table[mid];  // NOLINT
      return true;
    }
  }

  return false;
}

// VARIATION SELECTOR-16 requests the emoji presentation of the preceding
// character. Terminals draw it two cells wide.
constexpr uint32_t kEmojiPresentationSelector = 0xFE0F;
constexpr uint32_t kZeroWidthJoiner = 0x200D;
constexpr uint32_t kSoftHyphen = 0x00AD;

bool IsExtendedPictographic(uint32_t ucs) {
  return Bisearch(ucs, g_extended_pictographic);
}

bool IsEmojiModifier(uint32_t ucs) {
  return ucs >= 0x1F3FB && ucs <= 0x1F3FF;  // NOLINT
}

bool IsRegionalIndicator(uint32_t ucs) {
  return ucs >= 0x1F1E6 && ucs <= 0x1F1FF;  // NOLINT
}

// Tracks grapheme cluster state across codepoints in a UTF-8 string.
// When |grapheme_clustering| is true (DEC mode 2027), groups:
// - ZWJ emoji sequences (UAX #29 GB11: ExtPic Extend* ZWJ x ExtPic)
// - Regional indicator flag pairs (UAX #29 GB12/GB13: RI x RI)
// - Emoji skin-tone modifiers widening a narrow ExtPic base
// - Soft hyphen (U+00AD) as zero-width
struct GraphemeState {
  explicit GraphemeState(bool enabled) : grapheme_clustering(enabled) {}

  enum class Action {
    kIgnore,         // Zero-width format char with no preceding base glyph.
    kContinue,       // Attach to current glyph (0 extra cells).
    kContinueWiden,  // Attach to current glyph and widen it from 1 to 2 cells.
    kNewNarrow,      // Start a new 1-cell glyph.
    kNewWide,        // Start a new 2-cell glyph.
  };

  Action Step(uint32_t codepoint) {
    if (codepoint == '\n') {
      has_base_glyph = false;
      last_glyph_narrow = false;
      ri_odd = false;
      zwj_state = ZwjState::kNone;
      return Action::kNewNarrow;
    }

    if (ftxui::IsCombining(codepoint) ||
        (grapheme_clustering && codepoint == kSoftHyphen)) {
      ri_odd = false;

      const bool is_extend = Bisearch(codepoint, g_extend_characters);
      const bool was_ext_pic = (zwj_state == ZwjState::kExtPic);
      if (grapheme_clustering) {
        if (codepoint == kZeroWidthJoiner) {
          zwj_state = was_ext_pic ? ZwjState::kExtPicZwj : ZwjState::kNone;
        } else if (is_extend) {
          if (zwj_state == ZwjState::kExtPicZwj) {
            zwj_state = ZwjState::kNone;
          }
        } else {
          zwj_state = ZwjState::kNone;
        }
      }

      if (!has_base_glyph) {
        return is_extend ? Action::kContinue : Action::kIgnore;
      }

      const bool widens =
          (codepoint == kEmojiPresentationSelector) ||
          (grapheme_clustering && was_ext_pic && IsEmojiModifier(codepoint));
      if (widens && last_glyph_narrow) {
        last_glyph_narrow = false;
        return Action::kContinueWiden;
      }
      return Action::kContinue;
    }

    if (grapheme_clustering) {
      if (zwj_state == ZwjState::kExtPicZwj &&
          IsExtendedPictographic(codepoint)) {
        zwj_state = ZwjState::kExtPic;
        ri_odd = false;
        if (last_glyph_narrow) {
          last_glyph_narrow = false;
          return Action::kContinueWiden;
        }
        return Action::kContinue;
      }

      if (IsRegionalIndicator(codepoint)) {
        zwj_state = ZwjState::kNone;
        if (ri_odd) {
          ri_odd = false;
          last_glyph_narrow = false;
          return Action::kContinueWiden;
        }
        has_base_glyph = true;
        ri_odd = true;
        last_glyph_narrow = true;
        return Action::kNewNarrow;
      }

      ri_odd = false;
      zwj_state = IsExtendedPictographic(codepoint) ? ZwjState::kExtPic
                                                    : ZwjState::kNone;
    }

    has_base_glyph = true;
    if (ftxui::IsFullWidth(codepoint)) {
      last_glyph_narrow = false;
      return Action::kNewWide;
    }

    last_glyph_narrow = true;
    return Action::kNewNarrow;
  }

  enum class ZwjState { kNone, kExtPic, kExtPicZwj };
  bool grapheme_clustering = false;
  bool has_base_glyph = false;
  bool last_glyph_narrow = false;
  bool ri_odd = false;
  ZwjState zwj_state = ZwjState::kNone;
};

int codepoint_width(uint32_t ucs) {
  if (ftxui::IsControl(ucs)) {
    return -1;
  }

  if (ftxui::IsCombining(ucs)) {
    return 0;
  }

  if (ftxui::IsFullWidth(ucs)) {
    return 2;
  }

  return 1;
}

}  // namespace

namespace ftxui {

// From UTF8 encoded string |input|, eat in between 1 and 4 byte representing
// one codepoint. Put the codepoint into |ucs|. Start at |start| and update
// |end| to represent the beginning of the next byte to eat for consecutive
// executions.
bool EatCodePoint(std::string_view input,
                  size_t start,
                  size_t* end,
                  uint32_t* ucs) {
  if (start >= input.size()) {
    *end = start + 1;
    return false;
  }
  const uint8_t C0 = input[start];

  // 1 byte string.
  if ((C0 & 0b1000'0000) == 0b0000'0000) {  // NOLINT
    *ucs = C0 & 0b0111'1111;                // NOLINT
    *end = start + 1;
    return true;
  }

  // 2 byte string.
  if ((C0 & 0b1110'0000) == 0b1100'0000 &&  // NOLINT
      start + 1 < input.size()) {
    const uint8_t C1 = input[start + 1];
    *ucs = 0;
    *ucs += C0 & 0b0001'1111;  // NOLINT
    *ucs <<= 6;                // NOLINT
    *ucs += C1 & 0b0011'1111;  // NOLINT
    *end = start + 2;
    return true;
  }

  // 3 byte string.
  if ((C0 & 0b1111'0000) == 0b1110'0000 &&  // NOLINT
      start + 2 < input.size()) {
    const uint8_t C1 = input[start + 1];
    const uint8_t C2 = input[start + 2];
    *ucs = 0;
    *ucs += C0 & 0b0000'1111;  // NOLINT
    *ucs <<= 6;                // NOLINT
    *ucs += C1 & 0b0011'1111;  // NOLINT
    *ucs <<= 6;                // NOLINT
    *ucs += C2 & 0b0011'1111;  // NOLINT
    *end = start + 3;
    return true;
  }

  // 4 byte string.
  if ((C0 & 0b1111'1000) == 0b1111'0000 &&  // NOLINT
      start + 3 < input.size()) {
    const uint8_t C1 = input[start + 1];
    const uint8_t C2 = input[start + 2];
    const uint8_t C3 = input[start + 3];
    *ucs = 0;
    *ucs += C0 & 0b0000'0111;  // NOLINT
    *ucs <<= 6;                // NOLINT
    *ucs += C1 & 0b0011'1111;  // NOLINT
    *ucs <<= 6;                // NOLINT
    *ucs += C2 & 0b0011'1111;  // NOLINT
    *ucs <<= 6;                // NOLINT
    *ucs += C3 & 0b0011'1111;  // NOLINT
    *end = start + 4;
    return true;
  }

  *end = start + 1;
  return false;
}

// From UTF16 encoded string |input|, eat in between 1 and 4 byte representing
// one codepoint. Put the codepoint into |ucs|. Start at |start| and update
// |end| to represent the beginning of the next byte to eat for consecutive
// executions.
bool EatCodePoint(std::wstring_view input,
                  size_t start,
                  size_t* end,
                  uint32_t* ucs) {
  if (start >= input.size()) {
    *end = start + 1;
    return false;
  }

  // On linux wstring uses the UTF32 encoding:
  if constexpr (sizeof(wchar_t) == 4) {
    *ucs = input[start];  // NOLINT
    *end = start + 1;
    return true;
  }

  // On windows, wstring uses the UTF16 encoding:
  int32_t C0 = input[start];  // NOLINT

  // 1 word size:
  if (C0 < 0xd800 || C0 >= 0xdc00) {  // NOLINT
    *ucs = C0;
    *end = start + 1;
    return true;
  }

  // 2 word size:
  if (start + 1 >= input.size()) {
    *end = start + 2;
    return false;
  }

  int32_t C1 = input[start + 1];                         // NOLINT
  *ucs = ((C0 & 0x3ff) << 10) + (C1 & 0x3ff) + 0x10000;  // NOLINT
  *end = start + 2;
  return true;
}

bool IsCombining(uint32_t ucs) {
  return Bisearch(ucs, g_extend_characters) ||
         Bisearch(ucs, g_zero_width_characters);
}

bool IsFullWidth(uint32_t ucs) {
  if (ucs < 0x0300) {  // Quick path: // NOLINT
    return false;
  }

  return Bisearch(ucs, g_full_width_characters);
}

bool IsControl(uint32_t ucs) {
  if (ucs == 0) {
    return true;
  }
  if (ucs < 32) {  // NOLINT
    const uint32_t LINE_FEED = 10;
    return ucs != LINE_FEED;
  }
  if (ucs >= 0x7f && ucs < 0xa0) {  // NOLINT
    return true;
  }
  return false;
}

WordBreakProperty CodepointToWordBreakProperty(uint32_t codepoint) {
  WordBreakPropertyInterval interval = {0, 0, WBP::ALetter};
  std::ignore = Bisearch(codepoint, g_word_break_intervals, &interval);
  return interval.property;
}

int wchar_width(wchar_t ucs) {
  return codepoint_width(uint32_t(ucs));
}

int wstring_width(const std::wstring& text) {
  int width = 0;

  for (const wchar_t& it : text) {
    const int w = wchar_width(it);
    if (w < 0) {
      return -1;
    }
    width += w;
  }
  return width;
}

// Return how many cells the UTF8 encoded string |input| is taking when printed.
// Control characters are not taking any space, combining characters are
// modifying the previous character and are not taking any space, fullwidth
// characters are taking two cells and all the other characters are taking one
// cell.
int string_width(std::string_view input) {
  // 1-byte optimization: This function is often called on a single ASCII
  // character, so we can optimize this case by skipping the UTF8 decoding.
  if (input.size() == 1) {
    const char c = input[0];
    if (c >= 32 && c < 127) {  // NOLINT
      return 1;
    }
  }

  // ASCII optimization: If the string is pure ASCII, we can skip the UTF8
  // decoding and just count the number of characters, ignoring control
  // characters.
  bool is_pure_ascii = true;
  for (const char c : input) {
    if (c < 31 || c >= 127) {  // NOLINT
      is_pure_ascii = false;
      break;
    }
  }
  if (is_pure_ascii) {
    return static_cast<int>(input.size());
  }

  int width = 0;
  GraphemeState state(Terminal::detail::IsGraphemeClusteringEnabled());
  size_t start = 0;
  while (start < input.size()) {
    uint32_t codepoint = 0;
    if (!EatCodePoint(input, start, &start, &codepoint)) {
      continue;
    }

    if (IsControl(codepoint)) {
      continue;
    }

    switch (state.Step(codepoint)) {
      case GraphemeState::Action::kIgnore:
      case GraphemeState::Action::kContinue:
        break;
      case GraphemeState::Action::kContinueWiden:
      case GraphemeState::Action::kNewNarrow:
        width += 1;
        break;
      case GraphemeState::Action::kNewWide:
        width += 2;
        break;
    }
  }
  return width;
}

std::vector<std::string> Utf8ToGlyphs(std::string_view input) {
  std::vector<std::string> out;
  out.reserve(input.size());
  size_t last_glyph = 0;
  GraphemeState state(Terminal::detail::IsGraphemeClusteringEnabled());
  size_t start = 0;
  size_t end = 0;
  while (start < input.size()) {
    uint32_t codepoint = 0;
    if (!EatCodePoint(input, start, &end, &codepoint)) {
      start = end;
      continue;
    }

    const auto append = input.substr(start, end - start);
    start = end;

    // Ignore control characters.
    if (IsControl(codepoint)) {
      continue;
    }

    switch (state.Step(codepoint)) {
      case GraphemeState::Action::kIgnore:
        break;
      case GraphemeState::Action::kContinue:
        if (state.has_base_glyph && !out.empty()) {
          out[last_glyph] += append;
        }
        break;
      case GraphemeState::Action::kContinueWiden:
        if (state.has_base_glyph && !out.empty()) {
          out[last_glyph] += append;
          out.emplace_back("");
        }
        break;
      case GraphemeState::Action::kNewWide:
        last_glyph = out.size();
        out.emplace_back(append);
        out.emplace_back("");
        break;
      case GraphemeState::Action::kNewNarrow:
        last_glyph = out.size();
        out.emplace_back(append);
        break;
    }
  }
  return out;
}

size_t GlyphPrevious(std::string_view input, size_t start) {
  const bool grapheme_clustering =
      Terminal::detail::IsGraphemeClusteringEnabled();
  if (!grapheme_clustering) {
    while (true) {
      if (start == 0) {
        return 0;
      }
      start--;

      // Skip the UTF8 continuation bytes.
      if ((input[start] & 0b1100'0000) == 0b1000'0000) {
        continue;
      }

      uint32_t codepoint = 0;
      size_t end = 0;
      const bool eaten = EatCodePoint(input, start, &end, &codepoint);

      // Ignore invalid, control characters and combining characters.
      if (!eaten || IsControl(codepoint) || IsCombining(codepoint)) {
        continue;
      }

      return start;
    }
  }

  if (start == 0) {
    return 0;
  }

  auto step_back = [&](size_t pos, uint32_t* ucs, bool* eaten) -> size_t {
    while (pos > 0) {
      pos--;
      if ((input[pos] & 0b1100'0000) == 0b1000'0000) {
        continue;
      }
      size_t end = 0;
      *eaten = EatCodePoint(input, pos, &end, ucs);
      return pos;
    }
    *eaten = false;
    *ucs = 0;
    return 0;
  };

  // Find a safe anchor at or before |start| where no grapheme cluster can
  // span across, then step forward with GlyphNext().
  size_t anchor = start;
  while (anchor > 0) {
    uint32_t codepoint = 0;
    bool eaten = false;
    anchor = step_back(anchor, &codepoint, &eaten);
    if (!eaten || IsControl(codepoint) || IsCombining(codepoint) ||
        codepoint == kSoftHyphen || IsRegionalIndicator(codepoint)) {
      continue;
    }
    if (IsExtendedPictographic(codepoint)) {
      // An Extended_Pictographic only joins leftwards when preceded by U+200D.
      size_t peek = anchor;
      bool preceded_by_zwj = false;
      while (peek > 0) {
        uint32_t prev_cp = 0;
        bool prev_eaten = false;
        peek = step_back(peek, &prev_cp, &prev_eaten);
        if (!prev_eaten || IsControl(prev_cp)) {
          continue;
        }
        preceded_by_zwj = (prev_cp == kZeroWidthJoiner);
        break;
      }
      if (preceded_by_zwj) {
        continue;
      }
    }
    break;
  }

  size_t current = anchor;
  while (current < start) {
    const size_t next = GlyphNext(input, current);
    if (next >= start || next <= current) {
      return current;
    }
    current = next;
  }
  return current;
}

size_t GlyphNext(std::string_view input, size_t start) {
  GraphemeState state(Terminal::detail::IsGraphemeClusteringEnabled());
  bool glyph_found = false;
  while (start < input.size()) {
    size_t end = 0;
    uint32_t codepoint = 0;
    const bool eaten = EatCodePoint(input, start, &end, &codepoint);

    // Ignore invalid and control characters.
    if (!eaten || IsControl(codepoint)) {
      start = end;
      continue;
    }

    const auto action = state.Step(codepoint);
    if (action == GraphemeState::Action::kIgnore ||
        action == GraphemeState::Action::kContinue ||
        action == GraphemeState::Action::kContinueWiden) {
      start = end;
      continue;
    }

    // We eat the beginning of the next glyph. If we are eating the one
    // requested, return its start position immediately.
    if (glyph_found) {
      return static_cast<int>(start);
    }

    // Otherwise, skip this glyph and iterate:
    glyph_found = true;
    start = end;
  }
  return static_cast<int>(input.size());
}

size_t GlyphIterate(std::string_view input, int glyph_offset, size_t start) {
  if (glyph_offset >= 0) {
    for (int i = 0; i < glyph_offset; ++i) {
      start = GlyphNext(input, start);
    }
    return start;
  } else {
    for (int i = 0; i < -glyph_offset; ++i) {
      start = GlyphPrevious(input, start);
    }
    return start;
  }
}

std::vector<int> CellToGlyphIndex(std::string_view input) {
  int x = -1;
  GraphemeState state(Terminal::detail::IsGraphemeClusteringEnabled());
  std::vector<int> out;
  out.reserve(input.size());
  size_t start = 0;
  size_t end = 0;
  while (start < input.size()) {
    uint32_t codepoint = 0;
    const bool eaten = EatCodePoint(input, start, &end, &codepoint);
    start = end;

    // Ignore invalid / control characters.
    if (!eaten || IsControl(codepoint)) {
      continue;
    }

    switch (state.Step(codepoint)) {
      case GraphemeState::Action::kIgnore:
        break;
      case GraphemeState::Action::kContinue:
        if (x == -1) {
          ++x;
          out.push_back(x);
        }
        break;
      case GraphemeState::Action::kContinueWiden:
        if (x == -1) {
          ++x;
          out.push_back(x);
        }
        out.push_back(x);
        break;
      case GraphemeState::Action::kNewWide:
        ++x;
        out.push_back(x);
        out.push_back(x);
        break;
      case GraphemeState::Action::kNewNarrow:
        ++x;
        out.push_back(x);
        break;
    }
  }
  return out;
}

int GlyphCount(std::string_view input) {
  int size = 0;
  GraphemeState state(Terminal::detail::IsGraphemeClusteringEnabled());
  size_t start = 0;
  size_t end = 0;
  while (start < input.size()) {
    uint32_t codepoint = 0;
    const bool eaten = EatCodePoint(input, start, &end, &codepoint);
    start = end;

    // Ignore invalid characters:
    if (!eaten || IsControl(codepoint)) {
      continue;
    }

    const auto action = state.Step(codepoint);
    if (action == GraphemeState::Action::kIgnore) {
      continue;
    }
    // Ignore combining characters, except when they don't have a preceding to
    // combine with.
    if (action == GraphemeState::Action::kContinue ||
        action == GraphemeState::Action::kContinueWiden) {
      if (size == 0) {
        size++;
      }
      continue;
    }

    size++;
  }
  return size;
}

std::vector<WordBreakProperty> Utf8ToWordBreakProperty(std::string_view input) {
  std::vector<WordBreakProperty> out;
  out.reserve(input.size());
  GraphemeState state(Terminal::detail::IsGraphemeClusteringEnabled());
  size_t start = 0;
  size_t end = 0;
  while (start < input.size()) {
    uint32_t codepoint = 0;
    if (!EatCodePoint(input, start, &end, &codepoint)) {
      start = end;
      continue;
    }
    start = end;

    // Ignore control characters.
    if (IsControl(codepoint)) {
      continue;
    }

    const auto action = state.Step(codepoint);
    // Ignore combining / continuation characters.
    if (action == GraphemeState::Action::kIgnore ||
        action == GraphemeState::Action::kContinue ||
        action == GraphemeState::Action::kContinueWiden) {
      continue;
    }

    WordBreakPropertyInterval interval = {0, 0, WBP::ALetter};
    std::ignore = Bisearch(codepoint, g_word_break_intervals, &interval);
    out.push_back(interval.property);
  }
  return out;
}

/// Convert a std::wstring into a UTF8 std::string.
std::string to_string(std::wstring_view s) {
  std::string out;

  size_t i = 0;
  uint32_t codepoint = 0;
  while (EatCodePoint(s, i, &i, &codepoint)) {
    // Code point <-> UTF-8 conversion
    //
    // ┏━━━━━━━━┳━━━━━━━━┳━━━━━━━━┳━━━━━━━━┓
    // ┃Byte 1  ┃Byte 2  ┃Byte 3  ┃Byte 4  ┃
    // ┡━━━━━━━━╇━━━━━━━━╇━━━━━━━━╇━━━━━━━━┩
    // │0xxxxxxx│        │        │        │
    // ├────────┼────────┼────────┼────────┤
    // │110xxxxx│10xxxxxx│        │        │
    // ├────────┼────────┼────────┼────────┤
    // │1110xxxx│10xxxxxx│10xxxxxx│        │
    // ├────────┼────────┼────────┼────────┤
    // │11110xxx│10xxxxxx│10xxxxxx│10xxxxxx│
    // └────────┴────────┴────────┴────────┘

    // 1 byte UTF8
    if (codepoint <= 0b000'0000'0111'1111) {  // NOLINT
      const uint8_t p1 = codepoint;
      out.push_back(p1);  // NOLINT
      continue;
    }

    // 2 bytes UTF8
    if (codepoint <= 0b000'0111'1111'1111) {  // NOLINT
      uint8_t p2 = codepoint & 0b111111;      // NOLINT
      codepoint >>= 6;                        // NOLINT
      uint8_t p1 = codepoint;                 // NOLINT
      out.push_back(0b11000000 + p1);         // NOLINT
      out.push_back(0b10000000 + p2);         // NOLINT
      continue;
    }

    // 3 bytes UTF8
    if (codepoint <= 0b1111'1111'1111'1111) {  // NOLINT
      uint8_t p3 = codepoint & 0b111111;       // NOLINT
      codepoint >>= 6;                         // NOLINT
      uint8_t p2 = codepoint & 0b111111;       // NOLINT
      codepoint >>= 6;                         // NOLINT
      uint8_t p1 = codepoint;                  // NOLINT
      out.push_back(0b11100000 + p1);          // NOLINT
      out.push_back(0b10000000 + p2);          // NOLINT
      out.push_back(0b10000000 + p3);          // NOLINT
      continue;
    }

    // 4 bytes UTF8
    if (codepoint <= 0b1'0000'1111'1111'1111'1111) {  // NOLINT
      uint8_t p4 = codepoint & 0b111111;              // NOLINT
      codepoint >>= 6;                                // NOLINT
      uint8_t p3 = codepoint & 0b111111;              // NOLINT
      codepoint >>= 6;                                // NOLINT
      uint8_t p2 = codepoint & 0b111111;              // NOLINT
      codepoint >>= 6;                                // NOLINT
      uint8_t p1 = codepoint;                         // NOLINT
      out.push_back(0b11110000 + p1);                 // NOLINT
      out.push_back(0b10000000 + p2);                 // NOLINT
      out.push_back(0b10000000 + p3);                 // NOLINT
      out.push_back(0b10000000 + p4);                 // NOLINT
      continue;
    }

    // Something else?
  }
  return out;
}

/// Convert a UTF8 std::string into a std::wstring.
std::wstring to_wstring(std::string_view s) {
  std::wstring out;

  size_t i = 0;
  uint32_t codepoint = 0;
  while (EatCodePoint(s, i, &i, &codepoint)) {
    // On linux wstring are UTF32 encoded:
    if constexpr (sizeof(wchar_t) == 4) {
      out.push_back(codepoint);  // NOLINT
      continue;
    }

    // On Windows, wstring are UTF16 encoded:

    // Codepoint encoded using 1 word:
    // NOLINTNEXTLINE
    if (codepoint < 0xD800 || (codepoint > 0xDFFF && codepoint < 0x10000)) {
      uint16_t p0 = codepoint;  // NOLINT
      out.push_back(p0);        // NOLINT
      continue;
    }

    // Codepoint encoded using 2 words:
    codepoint -= 0x010000;                               // NOLINT
    uint16_t p0 = (((codepoint << 12) >> 22) + 0xD800);  // NOLINT
    uint16_t p1 = (((codepoint << 22) >> 22) + 0xDC00);  // NOLINT
    out.push_back(p0);                                   // NOLINT
    out.push_back(p1);                                   // NOLINT
  }
  return out;
}

}  // namespace ftxui
