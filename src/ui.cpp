#include <cstdint>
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

  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);

  // Enable Virtual Terminal Processing (for ANSI/VT escape sequences,
  // and 24-bit Color)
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

void UI::set_color(RGB fg, RGB bg) {
  // \x1b[38;2;R;G;Bm -> Sets Foreground RGB
  // \x1b[48;2;R;G;Bm -> Sets Background RGB
  std::cout << "\x1b[38;2;" << (int)fg.r << ";" << (int)fg.g << ";" << (int)fg.b
            << "m"
            << "\x1b[48;2;" << (int)bg.r << ";" << (int)bg.g << ";" << (int)bg.b
            << "m";
}

void UI::reset_color() {
  std::cout << "\x1b[0m"; // Resets text attributes and background colors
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

void render_player_hud() {
  UI::init();
  UI::clearscreen();

  // Title / Header in Royal Gold on Dark Panel
  UI::set_color(UI::Pal::RoyalGold, UI::Pal::Obsidian);
  UI::printc("=== CHARACTER STATUS ===", 0, 1);

  // Health Bar
  UI::set_color(UI::Pal::Crimson, UI::Pal::Shadow);
  UI::printr("HP: [████████░░] 80/100", 4, 4);

  // Mana Bar
  UI::set_color(UI::Pal::ArcaneBlue, UI::Pal::Shadow);
  UI::printr("MP: [██████████] 50/50", 4, 5);

  // Equipment Drop Notice using Item Rarity
  UI::set_color(UI::Pal::Parchment, UI::Pal::Shadow);
  UI::printc("Looted: ", -4, -2);

  UI::set_color(UI::Pal::Epic, UI::Pal::Shadow);
  UI::printc("Shadowforged Greatsword", 12, -2);

  UI::reset_color();
}
int main() {
  char choice = 'r';
  UI::init();

  render_player_hud();
  getchar();
  return 0;
}
