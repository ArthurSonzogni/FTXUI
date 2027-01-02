Changelog
=========

Next
====

### Component
- Bugfix: Fix integer overflows when moving a `Slider`. Dragging past the start
  of an unsigned slider, or pressing an arrow key near the limits of its type,
  used to jump to the opposite end. Large ranges gave a wrong value when using
  the mouse, and clicking a slider one cell long divided by zero. Thanks
  @mansur-akhmadi. See #1427.
- Bugfix: Frequent polling could split an arrow key or a UTF-8 character
  arriving in multiple reads. A lone Escape now times out on the first poll
  that reads no input bytes at least 50 ms after the last byte. This can
  make Escape feel slower, especially on Windows and WebAssembly. Pressing
  Escape followed by `a` before the timeout is processed can produce Alt+A.
  On Windows, key releases no longer restart the timeout. Thanks @czrocklee.
  See #1416.
- Bugfix: Calling `Loop` several times on the same `App` drew the new frame
  over the previous one, leaving parts of it on screen. The new frame is now
  drawn below. A nested app that exits, or is suspended, before drawing
  anything no longer erases the lines above it. See #809.
- Feature: Each frame is wrapped in a synchronized update (DEC mode 2026), so
  that the terminal presents it at once instead of while it is being drawn.
  This avoids tearing, notably over high-latency connections. Terminals not
  supporting it ignore it. See #1304.
- Feature: Support Alt+Arrow keys (word navigation for Left/Right) and
  Alt+Backspace (delete word backward) in the `Input` component.
- Feature: Support more editing shortcuts in the `Input` component, matching
  what macOS terminals send for Cmd and Option keys:
  - Ctrl+A / Ctrl+E: move to the beginning / end of the line.
  - Alt+B / Alt+F: move one word left / right.
  - Ctrl+W: delete the previous word.
  - Ctrl+U: delete up to the beginning of the line.
  - Alt+Delete, Ctrl+Delete, Alt+D: delete the next word.
  Add `Event::DeleteAlt` and `Event::DeleteCtrl`. Thanks @jsphweid. See #1089.
- Bugfix: Stop escape sequences from eating the ESC byte starting the next one.
  Pressing the ESC key while moving the mouse, or any sequence truncated by the
  terminal, used to be merged with the sequence following it, emitting its
  remaining bytes as text. An ESC is now always treated as the start of a new
  sequence. Thanks @Machillka. See #1345.
- Bugfix: Prevent labeled sliders from stretching vertically when placed in a
  container next to taller components. Thanks @Machillka. See #1340.
- Bugfix: Ensure horizontal and vertical containers initially select a focusable
  child, preventing lost focus when entering nested containers whose first
  child is non-focusable. Thanks @Machillka. See #1337.
- Bugfix: Propagate the container's active state through `CatchEvent`, preventing
  inactive wrapped components from incorrectly reporting `Active() == true`.
  Thanks @Machillka. See #1342.
- Bugfix: Update selection in horizontal and vertical containers when the
  selected child dynamically becomes unfocusable. Thanks @Machillka. See #1346.
- Bugfix: Drain all available terminal input each frame on POSIX, instead of at
  most 128 bytes. Fast trackpad scrolling no longer queues wheel events that
  delay subsequent input. Thanks @mati5kova. See #1348.
- Bugfix: Close an open `Dropdown` when another component takes the focus.
  Opening a dropdown placed above an open one used to leave both open and
  overlapping. Thanks @bleakglory. See #1278.
- Bugfix: `DropdownOption::open` now controls whether the dropdown is open. It
  used to be ignored in favor of `DropdownOption::checkbox.checked`. Both are
  now supported: the one bound to a variable wins, `open` first. Thanks
  @Ridho36. See #1363.
- Bugfix: Don't query the cursor shape on Apple's Terminal.app and GNU Screen.
  They don't support DECRQSS, and printed "$q q" on screen. Thanks @md81544.
  See #1217.
- Bugfix: Restore the terminal's default cursor shape on exit when it doesn't
  report its current one, instead of forcing a blinking block. Thanks
  @aaron-michaux. See #904.
- Bugfix: Ctrl+Right in `Input` now stops at the end of the current word when
  the cursor is on its last letter, instead of skipping an extra word. Thanks
  @pcbeingused333. See #1401.

### Dom
- Bugfix: `Canvas::DrawBlockEllipseFilled` no longer leaves out the top and
  bottom of narrow ellipses.
- Bugfix: `Canvas::DrawBlockOff` and `Canvas::DrawBlockToggle` now act on the
  same quadrant as `Canvas::DrawBlockOn`. The top-right and bottom-left
  quadrants used to be swapped, so erasing or toggling them affected the
  wrong quadrant. Thanks @waw666waw666. See #1419.
- Bugfix: `canvas` now only renders cells that were actually drawn, preserving
  underlying content when layered with `dbox`. Use `canvas(...) | clear_under`
  to clear the background. See #811.
- Bugfix: `LinearGradient` stops without an explicit position are now spread
  in order. With two or more of them in the middle, their colors used to be
  reversed. Thanks @davidscottpope-gif. See #1379.
- Bugfix: `vscroll_indicator` and `hscroll_indicator` no longer take the
  foreground color and style of the content scrolled below them. They keep
  the style of their parents, and only the background of the content.
  Thanks @its-pablo. See #1133.
- Bugfix: Avoid division by zero when selecting rows, columns, or rectangles on
  an empty table. Thanks @Machillka. See #1344.
- Bugfix: `Table` selections no longer wrap around when an index is out of
  range. For instance `SelectRows(2, -1)` on a 2-row table now selects nothing
  instead of the whole table. Thanks @lukester1975. See #806.
- Bugfix: `window` titles can be aligned again, e.g. `text(title) | hcenter`.
  Decorators on the title, like `color`, still only apply to the title's
  content, not the border. Thanks @alex-pat. See #1016.

### Screen
- Feature: Only print the cells that changed since the previous frame. This
  reduces the output a lot, which matters over high-latency connections.
  `Screen::ToString(std::string&, const Screen& previous)` is added for this.
  Thanks @mbacarella. See #1304.
- Bugfix: A fullwidth character drawn over the second half of another one, e.g.
  using `dbox`, no longer shifts the rest of the line to the left.
- Bugfix: Emoji with the presentation selector U+FE0F (e.g. ❤️) now take two
  cells, as drawn by modern terminals. They used to shift the rest of the line.
  Thanks @Darleanow. See #929.
- Bugfix: Invisible format characters (e.g. the zero width joiner of 👩‍💻, the
  zero width space, or a byte order mark), and the vowels and trailing
  consonants of decomposed Hangul, no longer take one cell. They used to shift
  the rest of the line. Thanks @Claniel. See #1422.
- Feature: Query and enable Unicode grapheme clustering (DEC mode 2027) in
  `App` (and enable it automatically on `kitty`), exposed via
  `Terminal::Quirks::GraphemeClustering()`. On terminals supporting grapheme
  clustering (e.g. kitty, ghostty, WezTerm, foot, Contour), ZWJ emoji sequences
  (e.g. 👩‍💻, 👨‍👩‍👧‍👦), flag pairs (e.g. 🇫🇷), emoji skin-tone modifiers on narrow
  bases (e.g. ☝🏽), and soft hyphens are measured and grouped as rendered by the
  terminal.
- Feature: Add `Color::GetRed()`, `GetGreen()`, `GetBlue()` and `GetAlpha()`.
  Palette colors are resolved to their RGB values. See #486.
- Bugfix: Colors are degraded to the terminal color support when printed,
  instead of when built. Colors built before the color support is known are no
  longer stuck with the wrong one, and `Color::RGB()` keeps its RGB values.
  Building an RGB color is also ~70x faster on non-truecolor terminals.
  See #1364.
- Feature: Add `Color::PrintTo(out, is_background_color, color_support)`, to
  print a color degraded to a given terminal color support.
- Bugfix: Terminal identification now takes precedence over the generic
  `TERM` values, like `xterm-256color`. Terminals identified as supporting 24bit
  colors are no longer limited to 256 colors. See #1364.
- Feature: Add `Box::Width()` and `Box::Height()`, returning the inclusive
  dimensions of a `Box` (or `0` when empty). Thanks @TPPPP72. See #1421.

### Build
- Feature: Build and test on Windows ARM64 in CI, and release packages for it,
  named `ftxui-<version>-win-arm64`. Thanks @nithin-aashik-mcw. See #1425.
- Bugfix: Export `gaugeCharset()` from the `ftxui.dom` module. It was added to
  the headers, but never re-exported, so it was unreachable from
  `import ftxui;`. The nine `flex_factor()` decorators (`flex_factor`,
  `flex_grow_factor`, `flex_shrink_factor` and their `x`/`y` variants) and
  `Terminal::TerminalInfo` / `Terminal::ComputeColorSupport` were missing the
  same way and are now exported too. Thanks @woquchonglang. See #1360.
- Bugfix: Give every source file a unique name. Visual Studio's own build
  system puts all the object files in one directory, so `dom/color.cpp` and
  `screen/color.cpp` overwrote each other, causing unresolved `color` and
  `bgcolor` symbols. Thanks @HDuft. See #896.
- Add `tools/check.py`, running repository checks in CI: unique source file
  names, the same sources built by CMake, Meson and Bazel, and license headers.
- Bugfix: Fix missing CMake targets namespace in exported package when C++20
  modules are enabled. Thanks @patlefort. See #1322.

### Dom
- Bugfix: Fill horizontal gaps with spaces during text selection so copying text
  from elements with spacing (such as `paragraph()`) preserves inter-word
  spaces. Thanks @aleroot. See #1318.

### Screen
- The Unicode tables are updated from 13.0.0 to 17.0.0. Code points assigned by
  the last four Unicode releases now get their real width and word break
  property, instead of falling back to one cell and `ALetter`. Note that a
  handful of code points already assigned in Unicode 13 became two cells wide
  in the meantime, most visibly the Yijing hexagrams (U+4DC0..U+4DFF), the Tai
  Xuan Jing symbols and the counting rod numerals; terminals still using an
  older table will disagree about those. Thanks @jagerman. See #1332.

### Doc
- Bugfix: Repair the WebAssembly examples published on GitHub Pages. They are
  cross-origin isolated by a ServiceWorker injecting the COOP/COEP headers,
  which only covered navigations and the `*.worker.js` file Emscripten used to
  emit for pthreads. Recent Emscripten spawns pthread workers from the main
  `*.js` file instead, so that file was served without COEP and `new Worker()`
  failed, leaving every example blank. The ServiceWorker now adds the headers
  to all same-origin responses.
- Bugfix: Stop the translated documentation pages from reloading in a loop.
  Translations are now built with the same header as the English docs, and the
  navigation script no longer clicks a link to the current page. Thanks
  @dfhx5694 and @beklauter. See #1230.
- Bugfix: Stop WebAssembly examples and documentation demos from padding empty
  `stdin` reads with NUL bytes, which flooded `component/print_key_press` with
  spurious `Event::Custom` entries. Thanks @czrocklee. See #1415.

7.0.3 (2026-08-06)
------------------

### Component
- Bugfix: Fix incorrect mouse position in non-alternate-screen modes. The
  cursor position request (used to convert mouse coordinates from screen
  space to frame space) could be sent asynchronously, after the cursor had
  already moved away from the frame's origin, causing the terminal's reply to
  be misread as the wrong offset. Regressed by the 7.0.2 throttle fix, which
  made the request's 500ms throttle actually engage for the first time. See
  #1310.

7.0.2 (2026-08-01)
------------------

### Component
- Bugfix: Fix high CPU usage (app and terminal emulator, e.g. tmux) caused by a
  cursor position request/reply feedback loop redrawing the screen at ~60fps in
  the non-alternate-screen modes. See #1302.
- Animation frames are now produced only when requested via
  `animation::RequestAnimationFrame()` (e.g. by `animation::Animator`), as in
  FTXUI 6. Receiving an event no longer implicitly triggers an animation
  frame.
- Bugfix: `App::PostEvent` is now thread safe again, as documented. Since the
  7.0.0 event loop rework it pushed into an unsynchronized buffer, racing with
  the main loop when called from another thread.
- Bugfix: Fix unbounded memory growth in the event buffer. A receiver used
  during terminal setup was kept for the whole `App` lifetime, retaining every
  subsequent event (including every mouse move).

### Dom
- Performance: `text` computes its requirement once and renders only the
  visible lines. This makes scrolling a large text inside a `frame`
  significantly faster. Thanks @patlefort. See #1309.
- Performance: `text` selection now only visits and stores the selected line
  range, instead of scanning and allocating one entry per line of the whole
  text on every frame.
- Feature: `gaugeCharset(progress, charset, direction = Direction::Right)`
  lets a gauge be rendered with a custom set of glyphs instead of the
  built-in block characters. Thanks @H3X-FF. See #1319.

7.0.1 (2026-07-14)
------------------

### Screen
- Bugfix: Restore TrueColor support on Windows Terminal (default to TrueColor on Windows and check `WT_SESSION` environment variable for WSL compatibility). See #1305.
- Feature: Honor the `NO_COLOR` environment variable (https://no-color.org). When set and non-empty, colors degrade to the terminal's default colors.
- Bugfix: Apple's Terminal.app (`TERM_PROGRAM=Apple_Terminal`) is now reported as `Palette256` instead of `TrueColor`; it does not support 24bit colors.
- Bugfix: An empty terminal name or terminal emulator name is now treated as unidentified by `Terminal::ComputeColorSupport`, instead of implying TrueColor support.
- Bugfix (Windows): Downgrade color support when the console rejects VT processing (legacy consoles), instead of emitting TrueColor escape sequences.
- Bugfix: Avoid segmentation fault / crash during static initialization if `Color::RGB` or other color constants are constructed globally/statically before `main()`. See #1303.


### Build
- Bugfix: Fix build failure when an older FTXUI is installed in a system
  include path (e.g. MacPorts upgrade). A CMake deduplication quirk was
  promoting the project's own `-I include/` to `-isystem`, causing package
  managers' `-I/opt/local/include` (which may contain stale headers) to
  win. See #1299, #1300.


7.0.0 (2026-06-13)
------------------

### Doc
- Fix broken Doxygen output. See @markmandel in #1029.
- Use Doxygen awesome. Add our own theme.
- Break the documentation into several pages.

### Build
- Feature: Support amalgamated version.
  This provides a single-header (`ftxui.hpp`) and single-source (`ftxui.cpp`)
  version of the library, as well as a truly single-file header-only version
  (`ftxui_all.hpp`).
  This is the easiest way to vendor FTXUI into your project.
  See #1252.
- Feature: Support umbrella header and target.
  Usage:
  ```cpp
  #include <ftxui/ftxui.hpp>
  ```
  CMake: `target_link_libraries(your_target PRIVATE ftxui::ftxui)`
  Bazel: `deps = ["@ftxui//:ftxui"]`
  See #1252.
- Feature: Support C++20 modules. 
  This requires:
  - Using the Ninja or MSVC generator
  - A recent Clang/GCC/MSVC compiler.
  - Cmake 3.28 or higher.
  Usage:
  ```cpp
  import ftxui;
  import ftxui.component;
  import ftxui.dom;
  import ftxui.screen;
  import ftxui.util;
  ```
  Thanks @mikomikotaishi for PR #1015.
- Consolidate C++20 code into named modules to reduce compile times and improve flexibility. Thanks @mikomikotaishi in #1221.
- Feature: Support Meson build system. Thanks @mintonmu in #1259.
- Remove dependency on 'pthread'.
- Bugfix: Bazel target @ftxui is now visible. Thanks @dskkato in #1157.
- ABI: Explicitly size all public enums to `uint8_t` for ABI layout stability.
- ABI: Add reserved virtual methods to `Screen` and `Node` for future
  extensibility without breaking ABI.

### General
- Breaking (Renames):
  - `Pixel` is renamed to `Cell`.
  - `Image` is renamed to `Surface`.
  - `ScreenInteractive` is renamed to `App`.
  - `PixelAt` method is renamed to `CellAt`.
  Compatibility aliases and headers are provided to avoid breaking existing code.

- Breaking. Move to `std::string_view` instead of `const std::string&` where
  applicable. This yields better interoperability with string literals and
  avoids unnecessary copies. Thanks @mikomikotaishi for PR #1154

### Component
- Feature: Improved signal handling. Upgrade signal interception to use POSIX `sigaction` for robust signal masking and cleanup handler preservation. Protect against double terminal restoration on exit using atomic raw-state tracking. Add support for additional POSIX signals (`SIGBUS`, `SIGSYS` as crash signals, and `SIGQUIT`, `SIGHUP` as deferred termination signals) and fix async-signal-safety issues in crash paths.
- Bugfix: Fix `Input` cursor visibility when using a custom `Renderer` on nested containers. See #1220. Thanks @nmarks99.
- Fix `Input` cursor positioning and scroll stability. See #1196. Thanks @739C1AE2.
- Fix `Input` support for non-ASCII characters in password mode. See #1196. Thanks @739C1AE2.
- Performance: Mitigate cursor flickering during redraw in `App`. See #1196. Thanks @739C1AE2.
- Feature: POSIX Piped Input Handling.
  - Allows FTXUI applications to read data from stdin (when piped) while still receiving keyboard input from the terminal.
  - Enabled by default.
  - Can be disabled using `App::HandlePipedInput(false)`.
  - Only available on Linux and macOS.
  Thanks @HarryPehkonen for PR #1094.
- Fix App::FixedSize screen stomps on the preceding terminal
  output. Thanks @zozowell in #1064.
- Fix vertical `ftxui::Slider`. The "up" key was previously decreasing the
  value. Thanks @its-pablo in #1093 for reporting the issue.
- Fix Windows UTF-16 key input handling. Emoji and other code points outside the
  Basic Multilingual Plane (BMP) are now correctly processed. Thanks @739C1AE2
  in #1160 for fixing the issue.
- Fix Input style is now colorschem agnostic. Thanks @Smail in #1170 for reporting
  and fixing the issue.
- Fix `App::Post(..)` is now thread safe. Thanks @739C1AE2 in
  ~1183 for reporting the issue. This regressed in non released versions.

### Dom
- Feature: Support newline `\n` within `text()` and `vtext()`. Thanks
  @mikomikotaishi in #1215.
- Bugfix: `dbox` now propagates focus from top-most layers to bottom-most
  layers, matching the visual representation. See #1213. Thanks @vtnerd.
- Feature: Support for table border decorators. This allows for instance to
  color the border of a table. Thanks @Sckab in #1186 for proposing it.
- Fix integer overflow in `ComputeShrinkHard`. Thanks @its-pablo in #1137 for
  reporting and fixing the issue.
- Add specialization for `vbox/hbox/dbox` to allow a container of Element as
  as input. Thanks @nbusser in #1117.
- Bugfix: In the gridbox, add the children to the tree so that the default
  behaviors inherited from Node are correctly implemented. Thanks KenReneris for
  #1070.
- Update: The `gauge` in a flexible now takes the available space in the
  opposite direction. Thanks @Ardet696 in #1203.
- Feature: Add parameterized `_factor` variants of flex decorators. These allow
  specifying custom grow/shrink factors:
  `flex_factor(grow, shrink)`, `flex_grow_factor(grow)`,
  `flex_shrink_factor(shrink)`, with `x` and `y` axis variants.
  Usage: `element | flex_grow_factor(3)`.

### Screen
- Performance: Collapse the per-row cursor walk-up in the non-clear
  `Screen::ResetPosition` into a single parameterized CSI cursor-up
  (`\x1B[<n>A`) instead of emitting one `\x1B[1A` per row. This reduces the
  per-frame escape bytes during steady-state redraw (e.g. ~197 -> 6 bytes for a
  50-row screen, ~33x). On-screen output is unchanged.
- Performance: Optimize `Screen::ToString()`, `Color::Print()` and
  `string_width()`. 
  This was achieved by:
  1. Skipping calling `string_width` for cells with single-byte data (the
     primary driver for performance gains).
  2. Pre-allocating memory for the output string.
  3. Optimizing the ASCII path for string width calculation.
  Benchmarks show a significant improvement:
  - Basic rendering: ~27% faster.
  - Text rendering: ~27% faster.
  - Styled rendering: ~38% faster.
  Thanks @killerdevildog for initiating (2) in #1188.

6.1.9 (2025-05-07)
------------

### Build
If all goes well (pending), ftxui should appear in the Bazel central repository.
It can be imported into your project using the following lines:

**MODULE.bazel**
```bazel
bazel_dep(name = "ftxui", version = "6.1.9")
```

Thanks @robinlinden and @kcc for the reviews.

### dom
- Bugfix: Restore the `dbox` behavior from ftxui 5.0.0. To apply bgcolor
  blending between the two layers, a new `dboxBlend` will be added.

6.1.8 (2025-05-01)
------------------

### Build
- Feature: Support `bazel` build system. See #1032.
  Proposed by Kostya Serebryany @kcc

  **BUILD.bazel**
  ```bazel
  deps = [
    // Depend on the whole library:
    "@ftxui//:ftxui",

    // Choose a specific submodule:
    "@ftxui//:component",
    "@ftxui//:dom",
    "@ftxui//:screen",
  ]
  ```

### Component
- Bugfix: Fix a crash with ResizeableSplit. See #1023.
  - Clamp screen size to terminal size.
  - Disallow `ResizeableSplit` with negative size.

### Dom
- Bugfix: Disallow specifying a negative size constraint. See #1023.


6.0.2 (2025-03-30)
-----

### Component
- BugFix: Fix major crash on Windows affecting all components. See #1020
- BugFix: Fix focusRelative.

6.0.1 (2025-03-28)
-----

Same as v6.0.0.

Due to a problem tag v6.0.0 was replaced. This isn't a good practice and affect
developers that started using it in the short timeframe. Submitting a new
release with the same content is the best way to fix this.

See #1017 and #1019.

6.0.0 (2025-03-23)
-----

### Component
- Feature: Add support for raw input. Allowing more keys to be detected.
- Feature: Add `App::ForceHandleCtrlC(false)` to allow component
  to fully override the default `Ctrl+C` handler.
- Feature: Add `App::ForceHandleCtrlZ(false)` to allow component
  to fully override the default `Ctrl+Z` handler.
- Feature: Add `Mouse::WeelLeft` and `Mouse::WeelRight` events on supported
  terminals.
- Feature: Add `Event::DebugString()`.
- Feature: Add support for `Input`'s insert mode. Add `InputOption::insert`
  option. Added by @mingsheng13.
- Feature: Add `DropdownOption` to configure the dropdown. See #826.
- Feature: Add support for Selection. Thanks @clement-roblot. See #926.
  - See `App::GetSelection()`.
  - See `App::SelectionChange(...)` listener.
- Bugfix/Breaking change: `Mouse transition`:
  - Detect when the mouse move, as opposed to being pressed.
    The Mouse::Moved motion was added.
  - Dragging the mouse with the left button pressed now avoids activating
    multiple checkboxes.
  - A couple of components are now activated when the mouse is pressed,
  as opposed to being released.
  This fixes: https://github.com/ArthurSonzogni/FTXUI/issues/773
  This fixes: https://github.com/ArthurSonzogni/FTXUI/issues/792
- Bugfix: mouse.control is now reported correctly.
- Feature: Add `App::FullscreenPrimaryScreen()`. This allows
  displaying a fullscreen component on the primary screen, as opposed to the
  alternate screen.
- Bugfix: `Input` `onchange` was not called on backspace or delete key.
  Fixed by @chrysante in chrysante in PR #776.
- Bugfix: Properly restore cursor shape on exit. See #792.
- Bugfix: Fix cursor position in when in the last column. See #831.
- Bugfix: Fix `ResizeableSplit` keyboard navigation. Fixed by #842.
- Bugfix: Fix `Menu` focus. See #841
- Feature: Add `ComponentBase::Index()`. This allows to get the index of a
  component in its parent. See #932
- Feature: Add `EntryState::index`. This allows to get the index of a menu entry.
  See #932
- Feature: Add `SliderOption::on_change`. This allows to set a callback when the
  slider value changes. See #938.
- Bugfix: Handle `Dropdown` with no entries.
- Bugfix: Fix crash in `LinearGradient` due to float precision and an off-by-one
          mistake. See #998.

### Dom
- Feature: Add `italic` decorator. For instance:
  ```cpp
  auto italic_text = text("Italic text") | italic;
  ```
  ```cpp
  auto italic_text = italic(text("Italic text"));
  ```
  Proposed by @kenReneris in #1009.
- Feature: Add `hscroll_indicator`. It display an horizontal indicator
  reflecting the current scroll position. Proposed by @ibrahimnasson in
  [issue 752](https://github.com/ArthurSonzogni/FTXUI/issues/752)
- Feature: Add `extend_beyond_screen` option to `Dimension::Fit(..)`, allowing
  the element to be larger than the screen. Proposed by @LordWhiro. See #572 and
  #949.
- Feature: Add support for Selection. Thanks @clement-roblot. See #926.
  - See `selectionColor` decorator.
  - See `selectionBackgroundColor` decorator.
  - See `selectionForegroundColor` decorator.
  - See `selectionStyle(style)` decorator.
  - See `selectionStyleReset` decorator.
- Breaking change: Change how "focus"/"select" are handled. This fixes the
  behavior.
- Breaking change: `Component::OnRender()` becomes the method to override to
  render a component. This replaces `Component::Render()` that is still in use
  to call the rendering method on the children. This change allows to fix a
  couple of issues around focus handling.

### Screen
- Feature: Add `Box::IsEmpty()`.
- Feature: Color transparency
    - Add `Color::RGBA(r,g,b,a)`.
    - Add `Color::HSVA(r,g,b,a)`.
    - Add `Color::Blend(Color)`.
    - Add `Color::IsOpaque()`

### Util
- Feature: Support arbitrary `Adapter` for `ConstStringListRef`. See #843.

### Build
- Support for cmake's "unity/jumbo" builds. Fixed by @ClausKlein.

5.0.0
-----

### Component
- Breaking: MenuDirection enum is renamed Direction
- Breaking: GaugeDirection enum is renamed Direction
- Breaking: Direction enum is renamed WidthOrHeight
- Breaking: Remove `ComponentBase` copy constructor/assignment.
- Breaking: MenuOption::entries is renamed MenuOption::entries_option.
- Breaking: `Ref<{Component}Option>` becomes `{Component}Option` in component constructors.
- Feature: `ResizeableSplit` now support arbitrary element as a separator.
- Feature: `input` is now supporting multiple lines.
- Feature: `input` style is now customizable.
- Bugfix: Support F1-F5 from OS terminal.
- Feature: Add struct based constructor:
  ```cpp
  Component Button(ButtonOption options);
  Component Checkbox(CheckboxOption options);
  Component Input(InputOption options);
  Component Menu(MenuOption options);
  Component MenuEntry(MenuEntryOption options);
  Component Radiobox(RadioboxOption options);
  Component Slider(SliderOption<T> options);
  Component ResizableSplit(ResizableSplitOption options);
  ```
- Feature: Add `App::TrackMouse(false)` disable mouse support.

### Dom
- Feature: Add `hyperlink` decorator. For instance:
  ```cpp
  auto link = text("Click here") | hyperlink("https://github.com/FTXUI")
  ```
  See the [OSC 8 page](https://gist.github.com/egmontkob/eb114294efbcd5adb1944c9f3cb5feda).
  FTXUI support proposed by @aaleino in [#662](https://github.com/ArthurSonzogni/FTXUI/issues/662).

### Screen
- Breaking: `WordBreakProperty` becomes a uint8_t enum. This yields a 0.8%
  performance improvement.
- Breaking: Remove user defined Pixel constructor and equality operator.
- Performance: 19% faster on benchmarks.


### Build
- Check version compatibility when using cmake find_package()
- Add `FTXUI_DEV_WARNING` options to turn on warnings when building FTXUI
- Turn OFF by default `FTXUI_BUILD_DOCS`
- Turn OFF by default `FTXUI_BUILD_EXAMPLE`

4.1.1
-----

### Component
- Fix: Support arrow keys in application mode
- Fix: Remove useless new line when using an alternative screen.

### Dom
- Feature: Add the dashed style for border and separator:
  - See `DASHED` enum, and  `separatorDashed()`, `borderDashed()` functions.
- Feature: Add colored borders.
  - See functions: `borderStyled(BorderStyle, Color)` and `borderStyled(Color)`.
- Feature: Add `LinearGradient`. It can be used in `color` and `bgColor`.
- Improvement: Color::Interpolate() uses gamma correction.
- Fix: Check the `graph` area is positive.

### Build/Install
- Use globally set CMAKE_CXX_STANDARD if it is set.
- Expose the pkg-config file
- Check version compatibility when using cmake find_package()

4.1.0  (Abandoned)
-----
This version is abandoned and must not be used. It introduced a breaking change in the API.

4.0.0
-----

### DOM
- Feature: more styles:
  - `strikethrough`
  - `underlinedDouble`
- Feature: Customize the cursor. Add the following decorators:
  - `focusCursorBlock`
  - `focusCursorBlockBlinking`
  - `focusCursorBar`
  - `focusCursorBarBlinking`
  - `focusCursorUnderline`
  - `focusCursorUnderlineBlinking`
- Bugfix: Fix `focus`/`select` when the `vbox`/`hbox`/`dbox` contains a
  `flexbox`
- Bugfix: Fix the selected/focused area. It used to be 1 cell larger/longer than
  requested
- Bugfix: Forward the selected/focused area from the child in gridbox.
- Bugfix: Fix incorrect Canvas computed dimensions.
- Bugfix: Support `vscroll_indicator` with a zero inner size.
- Bugfix: Fix `vscroll_indicator` hiding the last column.

### Component:
- Feature: Add the `Modal` component.
- Feature: `Slider` supports taking references for all its arguments.
- Feature: `Slider` supports `SliderOption`. It supports:
    - multiple directions.
    - multiple colors.
    - various values (value, min, max, increment).
- Feature: Define `App::Exit()`.
- Feature: Add `Loop` to give developers a better control on the main loop. This
  can be used to integrate FTXUI into another main loop, without taking the full
  control.
- Feature: `Input` supports CTRL+Left and CTRL+Right
- Feature: Use a blinking bar in the `Input` component.
- Improvement: The `Menu` keeps the focus when an entry is selected with the
  mouse.
- Bugfix: Add implementation of `ButtonOption::Border()`. It was missing.
- Bugfix: Provide the correct key for F1-F4 and F11.
- Feature: Add the `Hoverable` component decorators.

### Screen
- Feature: add `Box::Union(a,b) -> Box`
- Bugfix: Fix resetting `dim` clashing with resetting of `bold`.
- Feature: Add emscripten screen resize support.
- Bugfix: Add unicode 13 support for full width characters.
- Bugfix: Fix MSVC treating codecvt C++17 deprecated function as an error.

### Build
- Support using the google test version provided by the package manager.

3.0.0
-----

### Build
- **breaking**: The library prefix is now back to "lib" (the default). This
    means non-cmake users should not link against "libftxui-dom" for instance.

### Component
- **Animations** module! Components can implement the `OnAnimation` method and
  the animation::Animator to define some animated properties.
  - `Menu` now support animations.
  - `Button` now supports animations.
- Support SIGTSTP. (ctrl+z).
- Support task posting. `App::Post(Task)`.
- `Menu` can now be used in the 4 directions, using `MenuOption.direction`.
- `Menu` can display an animated underline, using
  `MenuOption.underline.enabled`.
- `Button` is now taking the focus in frame.
- **breaking** All the options are now using a transform function.
- **breaking** The `Toggle` component is now implemented using `Menu`.
- **bugfix** Container::Tab implements `Focusable()`.
- **bugfix** Improved default implementations of ComponentBase `Focusable()` and
  `ActiveChild()` methods.
- **bugfix** Automatically convert '\r' keys into '\n' for Linux programs that
  do not send the correct code for the return key, like the 'bind'.
  https://github.com/ArthurSonzogni/FTXUI/issues/337
- Add decorator for components:
  - `operator|(Component, ComponentDecorator)`
  - `operator|(Component, ElementDecorator)`
  - `operator|=(Component, ComponentDecorator)`
  - `operator|=(Component, ElementDecorator)`
  - Add the `Maybe` decorator.
  - Add the `CatchEvent` decorator.
  - Add the `Renderer` decorator.
- **breaking** remove the "deprecated.hpp" header and Input support for wide
    string.

### DOM:
- **breaking**: The `inverted` decorator now toggle in the inverted attribute.
- Add `gauge` for the 4 directions. Expose the following API:
```cpp
Element gauge(float ratio);
Element gaugeLeft(float ratio);
Element gaugeRight(float ratio);
Element gaugeUp(float ratio);
Element gaugeDown(float ratio);
Element gaugeDirection(float ratio, GaugeDirection);
```
- Add `separatorHSelector` and `separatorVSelector` elements. This can be used
  to highlight an area.
- Add the `automerge` decorator. This makes separator characters to be merged
  with others nearby.
- Fix the `Table` rendering function, to allow automerging characters.
- **Bugfix**: The `vscroll_indicator` now computes its offset and size
  correctly.
- Add the `operator|=(Element, Decorator)`

### Screen:
- Add: `Color::Interpolate(lambda, color_a, color_b)`.

2.0.0
-----

### Features:

#### Screen
- Add the `automerge` to the Pixel bit field. This now controls which pixels are
  automatically merged.

#### DOM:
- Add the `Canvas` class and `ElementFrom('canvas')` function. Together users of
  the library can draw using braille and block characters.
- Support `flexbox` dom elements. This is build symmetrically to the HTML one.
  All the following attributes are supported: direction, wrap, justify-content,
  align-items, align-content, gap
- Add the dom elements helper based on `flexbox`:
  - `paragraph`
  - `paragraphAlignLeft`
  - `paragraphAlignCenter`
  - `paragraphAlignRight`
  - `paragraphAlignJustify`
- Add the helper elements based on `flexbox`: `hflow()`, `vflow()`.
- Add: `focusPositionRelative` and `focusPosition`
- Add `Table` constructor from 2D vector of Element, instead of string.

#### Component 
- Add the `collapsible` component.
- Add the `App::WithRestoredIO`. This decorates a callback. This
  runs it with the terminal hooks temporarily uninstalled. This is useful if
  you want to execute command using directly stdin/stdout/sterr.

### Bug

#### Table
- The `table` horizontal and vertical separator are now correctly expanded.

#### Component 
- `Input` shouldn't take focus when hovered by the mouse.
- Modifying `Input`'s during on_enter/on_change event is now working correctly.

### Breaking changes:
- The behavior of `paragraph` has been modified. It now returns en Element,
  instead of a list of elements.

0.11.1
------

# Component
- Feature: Support for PageUp/PageDown/Home/End buttons.
- Bugfix: Check the selected element are within bounds for Dropdown.

# Build
- Bugfix: Package library using the "Release config". Not debug.

0.11
----

## github workflow
- Add Windows ad MacOS artefacts.
- Merge all the workflows.

## Bug
- On Unix system, fallback to {80,25} screen dimension on failure.

## CMake
- Support for shared library, via `BUILD_SHARED_LIBS` option.
- Add library version and symlinks.

0.10 (2021-09-30)
--------------------

## Bug
- Fix the automated merge of borders.

### Dom
- `Table()` class to build stylised table.
   See https://github.com/ArthurSonzogni/FTXUI/discussions/228
- `vscroll_indicator`. Show a scrollbar indicator on the right.
- `separatorEmpty`. A separator drawing nothing.
- `separatorFixed`. A separator drawing the provided character.

### Component
- `Maybe`: Display an component conditionally based on a boolean.
- `Dropdown`: A dropdown select list.

0.9 (2021-09-26)
----------------

The initial release where changelog where written.

This version includes:

### screen
- Style:
  - Bold.
  - Blink.
  - Dim.
  - Inverted.
  - Underlined.
  - Foreground color.
  - Background color.
- Support for UTF8 unicode.
  - Full wide character: 测试.
  - Combining characters: a⃒
- A Stencil buffer.
- Automatically merge box drawing characters.
- Detect terminal dimension.

### DOM

- Element:
  - `text` & `vtext`
  - `separator` and 5 variations.
  - `gauge`
  - `border` and 6 variations.
  - `window`
  - `spinner`
  - `paragraph` and `hflow`.

- Layout:
  - `hbox`
  - `vbox`
  - `dbox`
  - `gridbox`
  - `frame`: Drawing inside a virtual area, potentially larger than the real
             one.
  - `focus`, `select`: scroll the inner view of a frame, to be in view.
  - `flex` & 8 variations. `filler`
  
- Decorators:
  - `bold`
  - `dim`
  - `inverted`
  - `blink`
  - `color`
  - `bgcolor`
  - `clearunder`

### Component

- Container:
  - `Container::Vertical`
  - `Container::Horizontal`
  - `Container::Tab`
- `Button`
- `Checkbox`
- `Input`
- `Menu`
- `MenuEntry`
- `Radiobox`
- `Toggle`
- `Slider`
- `Renderer` & variations
- `CatchEvent`

### MISC

- Fuzzer
- Tests using gtest.
- Doxygen documentation
- IWYU
- 52 examples.
- Support for WebAssembly.
- Support for Window and fallback for broken terminal.
