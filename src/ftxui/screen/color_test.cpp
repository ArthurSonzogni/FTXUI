// Copyright 2022 Arthur Sonzogni. All rights reserved.
// Use of this source code is governed by the MIT license that can be found in
// the LICENSE file.
#include "ftxui/screen/color.hpp"
#include <gtest/gtest.h>
#include <cstdlib>  // for std::getenv, setenv, unsetenv
#include <optional>
#include <string>
#include "ftxui/screen/screen.hpp"
#include "ftxui/screen/terminal.hpp"

namespace ftxui {

// Regression test to ensure Color can be constructed statically before main()
// without causing a static initialization order crash.
const Color g_test_static_color = Color::RGB(10, 20, 30);



#if !defined(_WIN32)
namespace {
// Clear an environment variable for the duration of a scope, restoring its
// original value on destruction. ComputeColorSupport reads NO_COLOR and
// WT_SESSION from the environment; tests must not depend on the machine
// running them.
class ScopedClearEnv {
 public:
  explicit ScopedClearEnv(const char* name) : name_(name) {
    const char* value = std::getenv(name);  // NOLINT
    if (value != nullptr) {
      saved_ = value;
    }
    unsetenv(name);
  }
  ~ScopedClearEnv() {
    if (saved_) {
      setenv(name_, saved_->c_str(), 1);
    } else {
      unsetenv(name_);
    }
  }
  ScopedClearEnv(const ScopedClearEnv&) = delete;
  ScopedClearEnv& operator=(const ScopedClearEnv&) = delete;

 private:
  const char* name_;
  std::optional<std::string> saved_;
};
}  // namespace
#endif

TEST(ColorTest, PrintTransparent) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  EXPECT_EQ(Color().Print(false), "39");
  EXPECT_EQ(Color().Print(true), "49");
}

TEST(ColorTest, PrintColor16) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  EXPECT_EQ(Color(Color::Red).Print(false), "31");
  EXPECT_EQ(Color(Color::Red).Print(true), "41");
}

TEST(ColorTest, PrintColor256) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  EXPECT_EQ(Color(Color::DarkRed).Print(false), "38;5;52");
  EXPECT_EQ(Color(Color::DarkRed).Print(true), "48;5;52");
}

TEST(ColorTest, PrintTrueCOlor) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  EXPECT_EQ(Color::RGB(1, 2, 3).Print(false), "38;2;1;2;3");
  EXPECT_EQ(Color::RGB(1, 2, 3).Print(true), "48;2;1;2;3");
}

TEST(ColorTest, FallbackTo256) {
  Terminal::SetColorSupport(Terminal::Color::Palette256);
  EXPECT_EQ(Color::RGB(1, 2, 3).Print(false), "38;5;16");
}

TEST(ColorTest, FallbackTo16) {
  Terminal::SetColorSupport(Terminal::Color::Palette16);
  EXPECT_EQ(Color::RGB(1, 2, 3).Print(false), "30");
}

TEST(ColorTest, FallbackTo256Closest) {
  Terminal::SetColorSupport(Terminal::Color::Palette256);
  EXPECT_EQ(Color::RGB(215, 153, 33).Print(false), "38;5;172");   // Cube.
  EXPECT_EQ(Color::RGB(40, 40, 40).Print(false), "38;5;235");     // Grayscale.
  EXPECT_EQ(Color::RGB(115, 115, 115).Print(false), "38;5;243");  // Tie.
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
}

TEST(ColorTest, Palette256FallbackTo16) {
  Terminal::SetColorSupport(Terminal::Color::Palette16);
  EXPECT_EQ(Color(Color::DarkRed).Print(false), "31");
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
}

// Colors are degraded when printed, not when built. This matters for colors
// built before the terminal color support is known.
TEST(ColorTest, FallbackAtPrint) {
  Terminal::SetColorSupport(Terminal::Color::Palette16);
  const Color rgb = Color::RGB(215, 153, 33);
  const Color palette256 = Color::DarkRed;
  EXPECT_EQ(rgb.Print(false), "93");
  EXPECT_EQ(palette256.Print(false), "31");
  EXPECT_EQ(rgb.GetRed(), 215);
  EXPECT_EQ(rgb.GetGreen(), 153);
  EXPECT_EQ(rgb.GetBlue(), 33);

  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  EXPECT_EQ(rgb.Print(false), "38;2;215;153;33");
  EXPECT_EQ(palette256.Print(false), "38;5;52");
}

TEST(ColorTest, Literals) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  using namespace ftxui::literals;
  EXPECT_EQ(Color(0xABCDEF_rgb).Print(false), "38;2;171;205;239");
}

TEST(ColorTest, Interpolate) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);

  EXPECT_EQ(Color::Interpolate(0.3f, Color(), Color()).Print(false), "39");
  EXPECT_EQ(Color::Interpolate(0.3f, Color::Red, Color()).Print(false), "31");
  EXPECT_EQ(Color::Interpolate(0.7f, Color::Red, Color()).Print(false), "39");
  EXPECT_EQ(Color::Interpolate(0.3f, Color(), Color::Red).Print(false), "39");
  EXPECT_EQ(Color::Interpolate(0.7f, Color(), Color::Red).Print(false), "31");

  EXPECT_EQ(Color::Interpolate(0.3f,                       //
                               Color::RGB(1, 2, 3),        //
                               Color::RGB(244, 244, 123))  //
                .Print(false),
            "38;2;141;141;71");
  EXPECT_EQ(Color::Interpolate(0.7f,                       //
                               Color::RGB(1, 2, 3),        //
                               Color::RGB(244, 244, 123))  //
                .Print(false),
            "38;2;207;207;104");
  EXPECT_EQ(Color::Interpolate(0.7f,                       //
                               Color(Color::Red),          //
                               Color::RGB(244, 244, 123))  //
                .Print(false),
            "38;2;216;207;104");
  EXPECT_EQ(Color::Interpolate(0.7f,                       //
                               Color::RGB(244, 244, 123),  //
                               Color(Color::Plum1))        //
                .Print(false),
            "38;2;251;198;225");
}

TEST(ColorTest, HSV) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
  EXPECT_EQ(Color::HSV(0, 255, 255).Print(false), "38;2;255;0;0");
}

TEST(ColorTest, ComputeColorSupport) {
#if !defined(_WIN32)
  const ScopedClearEnv no_color("NO_COLOR");
  const ScopedClearEnv wt_session("WT_SESSION");

  EXPECT_EQ(Terminal::ComputeColorSupport("xterm", "256", "", "", "", {}),
            Terminal::Color::Palette256);
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm-256color", "", "", "", "", {}),
            Terminal::Color::Palette256);

  // An unidentified terminal without any hint only gets Palette16.
  EXPECT_EQ(Terminal::ComputeColorSupport("", "", "", "unknown", "unknown", {}),
            Terminal::Color::Palette16);
  // An empty terminal name is treated as unidentified.
  EXPECT_EQ(Terminal::ComputeColorSupport("", "", "", "", "", {}),
            Terminal::Color::Palette16);

  // Apple's Terminal.app supports 256 colors, but not 24bit ones.
  EXPECT_EQ(Terminal::ComputeColorSupport("", "", "Apple_Terminal", "unknown",
                                          "unknown", {}),
            Terminal::Color::Palette256);
  EXPECT_EQ(Terminal::ComputeColorSupport("", "", "iTerm.app", "unknown",
                                          "unknown", {}),
            Terminal::Color::TrueColor);

  // Terminal identification takes precedence over the generic TERM.
  // See https://github.com/ArthurSonzogni/FTXUI/issues/1364
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm-256color", "", "", "unknown",
                                          "kitty", {}),
            Terminal::Color::TrueColor);
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm-256color", "", "", "xterm",
                                          "unknown", {}),
            Terminal::Color::TrueColor);
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm-256color", "", "vscode",
                                          "unknown", "unknown", {}),
            Terminal::Color::TrueColor);
  EXPECT_EQ(Terminal::ComputeColorSupport("screen-256color", "", "", "unknown",
                                          "unknown", {}),
            Terminal::Color::Palette256);
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm", "rxvt-xpm", "", "urxvt",
                                          "unknown", {}),
            Terminal::Color::Palette256);
#endif
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm", "truecolor", "", "", "", {}),
            Terminal::Color::TrueColor);
  EXPECT_EQ(Terminal::ComputeColorSupport("kitty", "", "", "", "", {}),
            Terminal::Color::TrueColor);
}

#if !defined(_WIN32)
TEST(ColorTest, LinuxConsoleBrightForeground) {
  const ScopedClearEnv term("TERM");
  const auto support = Terminal::ColorSupport();
  Terminal::SetColorSupport(Terminal::Color::Palette16);
  Screen screen(2, 1);
  screen.CellAt(0, 0).foreground_color = Color::GreenLight;
  screen.CellAt(1, 0).foreground_color = Color::Green;

  setenv("TERM", "linux", 1);
  EXPECT_EQ(screen.ToString(),
            "\x1B[92m\x1B[49m \x1B[32m\x1B[49m\x1B[22m \x1B[39m\x1B[49m");

  screen.CellAt(1, 0).bold = true;
  EXPECT_EQ(
      screen.ToString(),
      "\x1B[92m\x1B[49m \x1B[1m\x1B[32m\x1B[49m \x1B[22m\x1B[39m\x1B[49m");

  screen.CellAt(1, 0).bold = false;
  screen.CellAt(0, 0).dim = screen.CellAt(1, 0).dim = true;
  EXPECT_EQ(screen.ToString(),
            "\x1B[2m\x1B[92m\x1B[49m \x1B[32m\x1B[49m\x1B[2m "
            "\x1B[22m\x1B[39m\x1B[49m");

  screen.CellAt(0, 0).dim = screen.CellAt(1, 0).dim = false;
  setenv("TERM", "xterm", 1);
  EXPECT_EQ(screen.ToString(),
            "\x1B[92m\x1B[49m \x1B[32m\x1B[49m \x1B[39m\x1B[49m");
  Terminal::SetColorSupport(support);
}

TEST(ColorTest, ComputeColorSupportWTSession) {
  const ScopedClearEnv no_color("NO_COLOR");
  const ScopedClearEnv wt_session("WT_SESSION");

  // Without WT_SESSION, an unidentified terminal only gets Palette16.
  EXPECT_EQ(Terminal::ComputeColorSupport("", "", "", "unknown", "unknown", {}),
            Terminal::Color::Palette16);

  // Windows Terminal sets WT_SESSION, including when running under WSL.
  setenv("WT_SESSION", "test_session_id", 1);
  EXPECT_EQ(Terminal::ComputeColorSupport("", "", "", "unknown", "unknown", {}),
            Terminal::Color::TrueColor);
}

TEST(ColorTest, ComputeColorSupportNoColor) {
  const ScopedClearEnv no_color("NO_COLOR");
  const ScopedClearEnv wt_session("WT_SESSION");

  // NO_COLOR (https://no-color.org) disables colors, even on a TrueColor
  // capable terminal.
  setenv("NO_COLOR", "1", 1);
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm", "truecolor", "", "unknown",
                                          "unknown", {}),
            Terminal::Color::Palette1);

  // NO_COLOR takes precedence over WT_SESSION.
  setenv("WT_SESSION", "test_session_id", 1);
  EXPECT_EQ(Terminal::ComputeColorSupport("", "", "", "unknown", "unknown", {}),
            Terminal::Color::Palette1);

  // An empty NO_COLOR is the same as an unset one.
  setenv("NO_COLOR", "", 1);
  unsetenv("WT_SESSION");
  EXPECT_EQ(Terminal::ComputeColorSupport("xterm", "truecolor", "", "unknown",
                                          "unknown", {}),
            Terminal::Color::TrueColor);
}
#endif

TEST(ColorTest, FallbackToPalette1) {
  Terminal::SetColorSupport(Terminal::Color::Palette1);
  // Every color degrades to the terminal's default colors.
  EXPECT_EQ(Color(Color::Red).Print(false), "39");
  EXPECT_EQ(Color(Color::Red).Print(true), "49");
  EXPECT_EQ(Color(Color::DarkRed).Print(false), "39");
  EXPECT_EQ(Color::RGB(1, 2, 3).Print(false), "39");
  EXPECT_EQ(Color::RGB(1, 2, 3).Print(true), "49");
  Terminal::SetColorSupport(Terminal::Color::TrueColor);
}

TEST(ColorTest, GetRGBA) {
  Terminal::SetColorSupport(Terminal::Color::TrueColor);

  const Color rgba = Color::RGBA(1, 2, 3, 4);
  EXPECT_EQ(rgba.GetRed(), 1);
  EXPECT_EQ(rgba.GetGreen(), 2);
  EXPECT_EQ(rgba.GetBlue(), 3);
  EXPECT_EQ(rgba.GetAlpha(), 4);

  const Color palette16 = Color::RedLight;  // #FF0000
  EXPECT_EQ(palette16.GetRed(), 255);
  EXPECT_EQ(palette16.GetGreen(), 0);
  EXPECT_EQ(palette16.GetBlue(), 0);
  EXPECT_EQ(palette16.GetAlpha(), 255);

  const Color palette256 = Color::Orange1;  // #FFAF00
  EXPECT_EQ(palette256.GetRed(), 255);
  EXPECT_EQ(palette256.GetGreen(), 175);
  EXPECT_EQ(palette256.GetBlue(), 0);
  EXPECT_EQ(palette256.GetAlpha(), 255);

  const Color transparent = Color::Default;
  EXPECT_EQ(transparent.GetRed(), 0);
  EXPECT_EQ(transparent.GetGreen(), 0);
  EXPECT_EQ(transparent.GetBlue(), 0);
  EXPECT_EQ(transparent.GetAlpha(), 0);
}

}  // namespace ftxui
