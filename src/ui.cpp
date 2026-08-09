#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#include "../include/ui.h"
#include "../include/game_data.h"
#include "../include/palette.h"
#include <chrono>
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void UI::update_dimensions() {
  GetConsoleScreenBufferInfo(UI::console, &UI::csbi);
  UI::width = UI::csbi.srWindow.Right - UI::csbi.srWindow.Left + 1;
  UI::height = UI::csbi.srWindow.Bottom - UI::csbi.srWindow.Top + 1;
}
void UI::init() {
  console = GetStdHandle(STD_OUTPUT_HANDLE);

  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);

  // Enable Virtual Terminal Processing (for ANSI/VT escape sequences,
  // and 24-bit Color)
  DWORD dwMode = 0;
  GetConsoleMode(console, &dwMode);
  dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
  SetConsoleMode(console, dwMode);
  UI::clear_buffer();
  std::cout << "\x1b[?1049h\x1b[?25l" << std::flush;

  set_default_bg_color(Pal::Shadow);
  update_dimensions();
}

void UI::clear_buffer() {
  render_buffer.str("");
  render_buffer.clear();

  // Apply background and clear screen VT codes to the buffer
  render_buffer << std::format("\x1b[48;2;{};{};{}m", default_bg_color.r,
                               default_bg_color.g, default_bg_color.b);
  render_buffer << "\x1b[2J\x1b[3J\x1b[H";
}

void UI::cleanup() {
  // 1. Return to Main Screen Buffer (?1049l)
  // 2. Show the cursor again (?25h)
  // 3. Reset colors (0m)
  std::cout << "\x1b[?1049l\x1b[?25h\x1b[0m" << std::flush;
}

void UI::render() {
  auto start_time = std::chrono::high_resolution_clock::now();
  UI::clear_buffer();

  game::cur_action = 0;
  game::sel_action = game::sel_action % (game::max_action + 1);
  if (game::sel_action == 0)
    game::sel_action = 1;
  if (!game::update_stack.empty()) {
    for (const auto &update : game::update_stack) {
      update->game_action();
    }
  }
  // Render from bottom to top
  for (const auto &view : game::view_stack) {
    view->draw();
  }

  game::update_stack.clear();
  // Action cursor logic
  game::max_action = game::cur_action;
  // Push the entire buffer to the console at once
  std::cout << render_buffer.str() << std::flush;

  auto end_time = std::chrono::high_resolution_clock::now();
  auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
      end_time - start_time);

  // Optional: Print the render time at the very bottom of the screen instantly
  std::cout << std::format("\x1b[{};1H\x1b[0mRender Time: {} us", height,
                           duration.count());
  hide_cursor();
}

void UI::set_cursor_pos(int x, int y) {
  render_buffer << std::format("\x1b[{};{}H", y + 1, x + 1);
}

void UI::show_cursor() { std::cout << "\x1b[?25h"; }
void UI::hide_cursor() { std::cout << "\x1b[?25l"; }

void UI::set_default_bg_color(RGB bg) { default_bg_color = bg; }

void UI::set_color(RGB fg, RGB bg, char temp) {
  if (temp != 't') {
    game::cur_fg = fg;
    game::cur_bg = bg;
  }
  // \x1b[38;2;R;G;Bm -> Sets Foreground RGB
  // \x1b[48;2;R;G;Bm -> Sets Background RGB
  render_buffer << "\x1b[38;2;" << (int)fg.r << ";" << (int)fg.g << ";"
                << (int)fg.b << "m"
                << "\x1b[48;2;" << (int)bg.r << ";" << (int)bg.g << ";"
                << (int)bg.b << "m";
}

void UI::reset_color() {
  // \x1b[0m resets all formatting to terminal defaults (usually black
  // background)
  render_buffer << "\x1b[0m";

  // Immediately re-apply our custom default background color so the
  // next printed text doesn't accidentally have a black background!
  render_buffer << "\x1b[48;2;" << (int)default_bg_color.r << ";"
                << (int)default_bg_color.g << ";" << (int)default_bg_color.b
                << "m";
}

bool UI::set_font(const wchar_t *font_name, short font_height,
                  short font_weight) {
  CONSOLE_FONT_INFOEX cfi;

  // CRITICAL: cbSize MUST be set to sizeof(CONSOLE_FONT_INFOEX),
  // otherwise SetCurrentConsoleFontEx will fail silently!
  cfi.cbSize = sizeof(CONSOLE_FONT_INFOEX);
  cfi.nFont = 0;
  cfi.dwFontSize.X = 0; // Let Windows calculate character width automatically
  cfi.dwFontSize.Y = font_height; // Character height in pixels
  cfi.FontFamily = FF_DONTCARE;
  cfi.FontWeight = font_weight; // e.g., FW_NORMAL (400) or FW_BOLD (700)

  // Copy the font face name into the wide-character array
  wcscpy_s(cfi.FaceName, font_name);

  // Apply the font to the console handle
  BOOL result = SetCurrentConsoleFontEx(console, FALSE, &cfi);

  if (result) {
    update_dimensions();
  }

  return result != 0;
}

bool UI::set_font(Font &font) {
  CONSOLE_FONT_INFOEX cfi;

  // CRITICAL: cbSize MUST be set to sizeof(CONSOLE_FONT_INFOEX),
  // otherwise SetCurrentConsoleFontEx will fail silently!
  cfi.cbSize = sizeof(CONSOLE_FONT_INFOEX);
  cfi.nFont = 0;
  cfi.dwFontSize.X = 0; // Let Windows calculate character width automatically
  cfi.dwFontSize.Y = font.font_height; // Character height in pixels
  cfi.FontFamily = FF_DONTCARE;
  cfi.FontWeight = font.font_weight; // e.g., FW_NORMAL (400) or FW_BOLD (700)

  // Copy the font face name into the wide-character array
  wcscpy_s(cfi.FaceName, font.font_name);

  // Apply the font to the console handle
  BOOL result = SetCurrentConsoleFontEx(console, FALSE, &cfi);

  if (result) {
    update_dimensions();
  }

  return result != 0;
}
static std::vector<std::string> get_lines(const std::string &text) {
  std::vector<std::string> lines;
  std::stringstream ss(text);
  std::string line;
  while (std::getline(ss, line, '\n')) {
    lines.push_back(line);
  }
  return lines;
}

static int resolve_y(int y_offset, int total_lines, int height) {
  if (y_offset == -1) { // Center align
    return (height - total_lines) / 2;
  } else if (y_offset == -2) { // Bottom align
    return height - total_lines;
  } else if (y_offset >= 0 && y_offset < height) {
    return y_offset;
  }
  return 0; // Default fallback
}

static int max_length(const std::vector<std::string> &lines) {
  int max = 0;
  for (const auto &line : lines) {
    if (max < line.length()) {
      max = line.length();
    }
  }
  return max;
}

void UI::printr(const std::string text, int x_offset, int y_offset, char type) {
  std::vector<std::string> lines = get_lines(text);
  int y = resolve_y(y_offset, lines.size(), height);
  int max = max_length(lines);

  for (const auto &line : lines) {
    int x = width - max + x_offset;
    set_cursor_pos(x, y++);
    if (type == 'a') {
      game::cur_action++;
      if (game::cur_action == game::sel_action && game::sel_action != 0) {
        set_color(Pal::Bronze, Pal::ArcaneBlue, 't');
        game::action_char = line[1];
      }
    }
    std::string fillend(max - line.length(), ' ');
    render_buffer << line << fillend;
    if (game::cur_action == game::sel_action && game::sel_action != 0) {
      set_color(game::cur_fg, game::cur_bg);
    }
  }
}

void UI::printl(const std::string text, int x_offset, int y_offset, char type) {
  std::vector<std::string> lines = get_lines(text);
  int y = resolve_y(y_offset, lines.size(), height);
  int max = max_length(lines);

  for (const auto &line : lines) {
    int x = x_offset;
    set_cursor_pos(x, y++);
    if (type == 'a') {
      game::cur_action++;
      if (game::cur_action == game::sel_action && game::sel_action != 0) {
        set_color(Pal::Bronze, Pal::ArcaneBlue, 't');
        game::action_char = line[1];
      }
    }
    std::string fillend(max - line.length(), ' ');
    render_buffer << line << fillend;
    if (game::cur_action == game::sel_action && game::sel_action != 0) {
      set_color(game::cur_fg, game::cur_bg);
    }
  }
}

void UI::printc(const std::string text, int x_offset, int y_offset, char type) {
  std::vector<std::string> lines = get_lines(text);
  int y = resolve_y(y_offset, lines.size(), height);
  int max = max_length(lines);

  for (const auto &line : lines) {
    int x = ((width - (int)max) / 2) + x_offset;
    set_cursor_pos(x, y++);

    if (type == 'a') {
      game::cur_action++;
      if (game::cur_action == game::sel_action && game::sel_action != 0) {
        set_color(Pal::Bronze, Pal::ArcaneBlue, 't');
        game::action_char = line[1];
      }
    }

    int total_pad = max - line.length();
    int left_pad = total_pad / 2;
    int right_pad = total_pad - left_pad; // Absorbs the odd remainder

    std::string fill_left(left_pad, ' ');
    std::string fill_right(right_pad, ' ');

    render_buffer << fill_left << line << fill_right;

    if (game::cur_action == game::sel_action && game::sel_action != 0) {
      set_color(game::cur_fg, game::cur_bg);
    }
  }
}
void UI::print(const std::string text, print_coord coord, text_align t_align,
               int x_offset, int y_offset, char type) {}
