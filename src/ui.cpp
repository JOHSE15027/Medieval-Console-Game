#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

#include "../include/ui.h"
#include <cstdio>
#include <sstream>
#include <string>
#include <vector>

void UI::init() {
  console = GetStdHandle(STD_OUTPUT_HANDLE);

  // Enable Virtual Terminal Processing (for ANSI/VT escape sequences)
  DWORD dwMode = 0;
  GetConsoleMode(console, &dwMode);
  dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
  SetConsoleMode(console, dwMode);

  refresh();
}

void UI::clearscreen() {
  DWORD chars_written;
  cursor_pos = {0, 0};
  DWORD cell_count = csbi.dwSize.X * csbi.dwSize.Y;

  FillConsoleOutputCharacterA(console, ' ', cell_count, cursor_pos,
                              &chars_written);

  FillConsoleOutputAttribute(console, default_attributes, cell_count,
                             cursor_pos, &chars_written);

  set_cursor_pos(0, 0);

  std::cout << "\x1b[3J" << std::flush;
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

void UI::set_color(Color fg, Color bg) {
  WORD fg_attr = static_cast<WORD>(fg);
  WORD bg_attr = static_cast<WORD>(bg)
                 << 4; // Shift left by 4 bits for background

  // Combine foreground and background bitmasks using bitwise OR
  SetConsoleTextAttribute(console, fg_attr | bg_attr);
}

void UI::reset_color() {
  // Restore initial active color palette
  SetConsoleTextAttribute(console, default_attributes);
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

void UI::printr(const std::string text, int x_offset, int y_offset) {
  std::vector<std::string> lines = get_lines(text);
  int y = resolve_y(y_offset, lines.size(), height);

  for (const auto &line : lines) {
    int x = width - line.length() + x_offset;
    set_cursor_pos(x, y++);
    std::cout << line;
  }
}

void UI::printl(const std::string text, int x_offset, int y_offset) {
  std::vector<std::string> lines = get_lines(text);
  int y = resolve_y(y_offset, lines.size(), height);

  for (const auto &line : lines) {
    int x = x_offset;
    set_cursor_pos(x, y++);
    std::cout << line;
  }
}

void UI::printc(const std::string text, int x_offset, int y_offset) {
  std::vector<std::string> lines = get_lines(text);
  int y = resolve_y(y_offset, lines.size(), height);

  for (const auto &line : lines) {
    int x = ((width - (int)line.length()) / 2) + x_offset;
    set_cursor_pos(x, y++);
    std::cout << line;
  }
}

int main() {
  char choice = 'r';
  UI::init();
  // while (choice != 'q') {
  //   UI::refresh();
  //
  //   std::string r =
  //       "This is on the right.\nIs it?\nNo way Gentlemen,\n I am learning.";
  //   std::string l =
  //       "Even child can do this,\nRight?\nBullshit my classmates can "
  //       "\nstruggle to do this.";
  //   std::string c =
  //       "Wow is it on the top \nor bottom?\nOnly God Know the Truth.";
  //
  //   UI::printr(r);
  //   UI::set_color(UI::Color::BRIGHT_WHITE, UI::Color::BLUE);
  //   UI::printc(c);
  //   UI::printl(l);
  //   UI::set_color(UI::Color::BRIGHT_RED, UI::Color::BRIGHT_BLACK);
  //   UI::printr(r, 0, -1);
  //   UI::printc(c, 0, -2);
  //   UI::set_color(UI::Color::MAGENTA, UI::Color::GREEN);
  //   UI::printl(l, 5, -1);
  //   UI::reset_color();
  //   std::cin >> choice;
  // }
  UI::Color f;
  UI::Color b;
  for (int i = 0; i < 16; i++) {
    for (int j = 0; j < 16; j++) {
      f = UI::Color(i);
      b = UI::Color(j);
      UI::set_color(f, b);
      std::cout << " " << 2.i << ',' << 2.j;
    }
    std::cout << std::endl;
  }
  getchar();
  return 0;
}
