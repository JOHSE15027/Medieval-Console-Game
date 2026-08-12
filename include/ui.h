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
  bool operator==(const RGB &) const = default;
};

enum class Print_Type {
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
  bool operator==(const StyleCode &) const = default;
};

struct Font {
  const wchar_t *font_name;
  short font_height;
  short font_weight;
};

struct Color {
  RGB fg = {225, 180, 35};
  RGB bg = {12, 10, 15};
  StyleCode style_code = {"", ""};
  bool operator==(const Color &other) const {
    return fg == other.fg && bg == other.bg && style_code == other.style_code;
    // Note: fields like fg, bg, style_code must also support '=='
  }
};

enum Print_COORD {
  TopLeft = 0,
  TopCenter,
  TopRight,
  MiddleLeft,
  MiddleCenter,
  MiddleRight,
  BottomLeft,
  BottomCenter,
  BottomRight
};
enum class Text_Align { Left, Center, Right };

inline RGB default_bg_color = {0, 0, 0}; // Track the global background color

struct Print_Block {
  std::string text;
  Print_Type type = Print_Type::Default;
  Text_Align t_align = Text_Align::Left;
  int x_offset = 0;
  int y_offset = 0;
};

inline std::map<Print_COORD, std::vector<Print_Block>> render_queue;
inline std::stringstream render_buffer;

void update_dimensions();

void init();
void clear_buffer();
void cleanup();
void render();
void build_render_queue();
void buffer_render_queue();
void render_frame();
void set_cursor_pos(int x, int y);
void show_cursor();
void hide_cursor();

void set_default_bg_color(RGB bg);
void set_color(RGB fg, RGB bg = default_bg_color, char temp = 'n');
void reset_color();

bool set_font(const wchar_t *font_name, short font_height = 20,
              short font_weight = FW_NORMAL);
bool set_font(Font &f);

int resolve_x_start(int x_coord);
int resolve_y_start(int y_coord);
int resolve_x_cur(int x_coord, int x_start, int max, Print_Block &block);
int resolve_y_cur(int y_coord, int y_start, int max, Print_Block &block);
std::vector<std::string> get_lines(const std::string &text);
void align_text(std::string &line, int max, Text_Align align = Text_Align::Left,
                int x_offset = 0);
int max_length(const std::vector<std::string> &lines);

void print(const std::string text, Print_COORD coord = Print_COORD::TopLeft,
           Text_Align t_align = Text_Align::Left, int x_offset = 0,
           int y_offset = 0, Print_Type type = Print_Type::Default);
} // namespace UI
