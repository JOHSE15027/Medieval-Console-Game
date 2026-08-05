#include "game_data.h"
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#include "../include/ui.h"
#include <sstream>
#include <string>
#include <vector>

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

  set_default_bg_color(UI::Pal::Shadow);
  refresh();
}

void UI::clearscreen() {
  cursor_pos = {0, 0};

  // 1. Apply the custom background color before clearing
  std::cout << "\x1b[48;2;" << (int)default_bg_color.r << ";"
            << (int)default_bg_color.g << ";" << (int)default_bg_color.b << "m";

  // 2. Clear entire screen (2J), clear scrollback (3J), move cursor to home (H)
  std::cout << "\x1b[2J\x1b[3J\x1b[H" << std::flush;

  set_cursor_pos(0, 0);
}

void UI::refresh() {
  // refresh() -> refreshs the console, csbi, width, height,
  // and clears console window.
  console = GetStdHandle(STD_OUTPUT_HANDLE);
  GetConsoleScreenBufferInfo(console, &csbi);

  width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
  height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

  COORD new_buffer_size = {(SHORT)width, (SHORT)height};
  SetConsoleScreenBufferSize(console, new_buffer_size);
  // Capture initial color palette defaults on first launch
  static bool first_run = true;
  if (first_run) {
    default_attributes = csbi.wAttributes;
    first_run = false;
  }
  clearscreen();
}

void UI::set_cursor_pos(int x, int y) {
  cursor_pos = {(short)x, (short)y};
  SetConsoleCursorPosition(console, cursor_pos);
}

void UI::set_default_bg_color(RGB bg) { default_bg_color = bg; }

void UI::set_color(RGB fg, RGB bg, char temp) {
  if (temp != 't') {
    game::cur_fg = fg;
    game::cur_bg = bg;
  }
  // \x1b[38;2;R;G;Bm -> Sets Foreground RGB
  // \x1b[48;2;R;G;Bm -> Sets Background RGB
  std::cout << "\x1b[38;2;" << (int)fg.r << ";" << (int)fg.g << ";" << (int)fg.b
            << "m"
            << "\x1b[48;2;" << (int)bg.r << ";" << (int)bg.g << ";" << (int)bg.b
            << "m";
}

void UI::reset_color() {
  // \x1b[0m resets all formatting to terminal defaults (usually black
  // background)
  std::cout << "\x1b[0m";

  // Immediately re-apply our custom default background color so the
  // next printed text doesn't accidentally have a black background!
  std::cout << "\x1b[48;2;" << (int)default_bg_color.r << ";"
            << (int)default_bg_color.g << ";" << (int)default_bg_color.b << "m";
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
    // Recalculate window grid width & height since character size changed
    refresh();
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
        set_color(UI::Pal::Bronze, UI::Pal::ArcaneBlue, 't');
        game::action_char = line[1];
      }
    }
    std::string fillend(max - line.length(), ' ');
    std::cout << line << fillend;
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
        set_color(UI::Pal::Bronze, UI::Pal::ArcaneBlue, 't');
        game::action_char = line[1];
      }
    }
    std::string fillend(max - line.length(), ' ');
    std::cout << line << fillend;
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
    std::string fillend((max - line.length()) / 2, ' ');
    std::cout << fillend << line << fillend;
  }
}
