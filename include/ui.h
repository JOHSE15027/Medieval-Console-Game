#pragma once

#include <iostream>
#include <sstream>
#include <string>
#include <windows.h>

namespace UI {
inline HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
inline CONSOLE_SCREEN_BUFFER_INFO csbi;
inline COORD cursor_pos;
inline int width;
inline int height;
inline WORD default_attributes = FOREGROUND_RED | FOREGROUND_GREEN |
                                 FOREGROUND_BLUE; // Default White on Black

// Strongly typed color palette mapped directly to Win32 bitwise color values
enum class Color : WORD {
  BLACK = 0,
  BLUE = FOREGROUND_BLUE,
  GREEN = FOREGROUND_GREEN,
  CYAN = FOREGROUND_GREEN | FOREGROUND_BLUE,
  RED = FOREGROUND_RED,
  MAGENTA = FOREGROUND_RED | FOREGROUND_BLUE,
  YELLOW = FOREGROUND_RED | FOREGROUND_GREEN,
  WHITE = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,

  // Bright (Intensity) Variants
  BRIGHT_BLACK = FOREGROUND_INTENSITY, // Gray
  BRIGHT_BLUE = FOREGROUND_BLUE | FOREGROUND_INTENSITY,
  BRIGHT_GREEN = FOREGROUND_GREEN | FOREGROUND_INTENSITY,
  BRIGHT_CYAN = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY,
  BRIGHT_RED = FOREGROUND_RED | FOREGROUND_INTENSITY,
  BRIGHT_MAGENTA = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY,
  BRIGHT_YELLOW = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY,
  BRIGHT_WHITE =
      FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY
};

void init();
void clearscreen();
void refresh(); // refresh() -> refreshs the console, csbi, width, and height.
void set_cursor_pos(int x, int y);

void set_color(Color fg, Color bg = Color::BLACK);
void reset_color();

void printr(const std::string text, int x_offset = 0, int y_offset = 0);
void printl(const std::string text, int x_offset = 0, int y_offset = 0);
void printc(const std::string text, int x_offset = 0, int y_offset = 0);
} // namespace UI
