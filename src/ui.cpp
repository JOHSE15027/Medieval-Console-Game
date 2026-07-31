#include "../include/ui.h"
#include <consoleapi2.h>
#include <cstdio>
#include <sstream>
#include <string>

void UI::refresh() {
  // refresh() -> refreshs the console, csbi, width, and height.
  console = GetStdHandle(STD_OUTPUT_HANDLE);
  GetConsoleScreenBufferInfo(console, &csbi);

  width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
  height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

void UI::set_cursor_pos(int x, int y) {
  cursor_pos = {(short)x, (short)y};
  SetConsoleCursorPosition(console, cursor_pos);
}
void UI::printr(const std::string text, int x_offset, int y_offset) {
  int x_start, y_start, x, y;
  if (y_offset == -1) {
    y_start = height / 2;
  } else if (y_offset == -2) {
    y_start = height - 1;
  } else if (y_offset < height) {
    y_start = y_offset;
  }
  x_start = width + x_offset;

  std::stringstream ss(text);
  std::string cur_line;

  y = y_start;

  while (std::getline(ss, cur_line, '\n')) {
    int x = x_start - cur_line.length();
    set_cursor_pos(x, y);
    std::cout << cur_line;
    if (y_start == (height - 1)) {
      y--;
    } else {
      y++;
    }
  }
}
void UI::printl(const std::string text, int x_offset, int y_offset) {
  int x_start, y_start, x, y;
  if (y_offset == -1) {
    y_start = height / 2;
  } else if (y_offset == -2) {
    y_start = height - 1;
  } else if (y_offset < height) {
    y_start = y_offset;
  }
  x_start = x_offset;

  std::stringstream ss(text);
  std::string cur_line;

  y = y_start;

  while (std::getline(ss, cur_line, '\n')) {
    int x = x_start;
    set_cursor_pos(x, y);
    std::cout << cur_line;
    if (y_start == (height - 1)) {
      y--;
    } else {
      y++;
    }
  }
}
void UI::printc(const std::string text, int x_offset, int y_offset) {
  int x_start, y_start, x, y;
  if (y_offset == -1) {
    y_start = height / 2;
  } else if (y_offset == -2) {
    y_start = height - 1;
  } else if (y_offset < height) {
    y_start = y_offset;
  }
  x_start = width + x_offset;

  std::stringstream ss(text);
  std::string cur_line;

  y = y_start;

  while (std::getline(ss, cur_line, '\n')) {
    int x = (x_start - cur_line.length()) / 2;
    set_cursor_pos(x, y);
    std::cout << cur_line;
    if (y_start == (height - 1)) {
      y--;
    } else {
      y++;
    }
  }
}

int main() {
  UI::refresh();

  std::string r =
      "This is on the right.\nIs it?\nNo way Gentlemen,\n I am learning.";
  std::string l = "Even child can do this,\nRight?\nBullshit my classmates can "
                  "\nstruggle to do this.";
  std::string c = "Wow is it on the top \nor bottom?\nOnly God Know the Truth.";

  UI::printr(r);
  UI::printc(c);
  UI::printl(l);
  UI::printr(r, 0, -1);
  UI::printc(c, 0, -2);
  UI::printl(l, 5, -1);
  getchar();
  return 0;
}
