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

void refresh(); // refresh() -> refreshs the console, csbi, width, and height.
// void get_console_size(int &width, int &height);
void set_cursor_pos(int x, int y);
void printr(const std::string text, int x_offset = 0, int y_offset = 0);
void printl(const std::string text, int x_offset = 0, int y_offset = 0);
void printc(const std::string text, int x_offset = 0, int y_offset = 0);
} // namespace UI
