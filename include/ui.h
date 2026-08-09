#pragma once

#include <map>
#include <vector>
#ifndef NOMINMAX
#define NOMINMAX
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <cstdint>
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

struct RGB {
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;
};

enum class print_type {
  Default,
  Resource,
  Action,
  Selected,
  Warning,
  Notification,
  Disabled
};

struct StyleCode {
  std::string enable;
  std::string disable;
};

struct Font {
  const wchar_t *font_name;
  short font_height;
  short font_weight;
};

struct Color {
  RGB fg = {225, 180, 35};
  RGB bg = {12, 10, 15};
};

enum class print_coord {
  TopLeft,
  TopCenter,
  TopRight,
  MiddleLeft,
  MiddleCenter,
  MiddleRight,
  BottomLeft,
  BottomCenter,
  BottomRight
};
enum class text_align { Left, Center, Right };

inline RGB default_bg_color = {0, 0, 0}; // Track the global background color

struct Print_Block {
  std::string text;
  char type = 'd';
  text_align t_align = text_align::Left;
  int x_offset = 0;
  int y_offset = 0;
};

inline std::map<print_coord, std::vector<Print_Block>> render_queue;
inline std::stringstream render_buffer;

void update_dimensions();

void init();
void clear_buffer();
void cleanup();
void render();
void set_cursor_pos(int x, int y);
void show_cursor();
void hide_cursor();

void set_default_bg_color(RGB bg);
void set_color(RGB fg, RGB bg = default_bg_color, char temp = 'n');
void reset_color();

bool set_font(const wchar_t *font_name, short font_height = 20,
              short font_weight = FW_NORMAL);
bool set_font(Font &f);

void print(const std::string text, print_coord coord = print_coord::TopLeft,
           text_align t_align = text_align::Left, int x_offset = 0,
           int y_offset = 0, char type = 'd');
} // namespace UI
