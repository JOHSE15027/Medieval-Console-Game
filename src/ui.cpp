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

  std::cout << render_buffer.str() << std::flush;
  hide_cursor();
}

void UI::build_render_queue() {

  if (!game::update_stack.empty()) {
    for (const auto &update : game::update_stack) {
      update->game_action();
    }
  }
  game::update_stack.clear();
  for (const auto &view : game::view_stack) {
    view->draw();
  }
}

void UI::buffer_render_queue() {
  for (auto &[print_coord, blocks] : render_queue) {
    if (blocks.empty())
      continue;
    int x_start = resolve_x_start(print_coord % 3);
    int y_start = resolve_y_start(print_coord / 3);
    int x_cur = 0, y_cur = 0;
    for (auto &block : blocks) {
      cur_theme.set_theme(block.type);
      auto lines = get_lines(block.text);
      int max = max_length(lines);
      x_cur = (!x_cur) ? resolve_x_cur(print_coord % 3, x_start, max, block)
                       : x_cur;
      y_cur = (!y_cur)
                  ? resolve_y_cur(print_coord / 3, y_start, lines.size(), block)
                  : y_cur;
      for (std::string line : lines) {
        if (block.type == Print_Type::Action) {
          game::cur_action++;
          if (game::sel_action == game::cur_action) {
            cur_theme.set_theme(Print_Type::Selected);
            game::action_char = line[1];
          }
        }
        set_cursor_pos(x_cur, y_cur++);
        align_text(line, max, block.t_align, block.x_offset);
        render_buffer << line;
        if (block.type == Print_Type::Action &&
            game::sel_action == game::cur_action) {
          cur_theme.set_theme(block.type);
        }
      }
    }
  }
  render_queue.clear();
}

void UI::render_frame() {
  auto start_time = std::chrono::high_resolution_clock::now();
  UI::clear_buffer();

  game::cur_action = 0;
  if (game::sel_action <= 0)
    game::sel_action = game::max_action;
  game::sel_action = game::sel_action % (game::max_action + 1);
  if (game::sel_action <= 0) {
    game::sel_action = 1;
  }

  build_render_queue();
  buffer_render_queue();
  render();

  game::max_action = game::cur_action;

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
std::vector<std::string> UI::get_lines(const std::string &text) {
  std::vector<std::string> lines;
  std::stringstream ss(text);
  std::string line;
  while (std::getline(ss, line, '\n')) {
    lines.push_back(line);
  }
  return lines;
}

int UI::resolve_x_start(int x_coord) {
  if (x_coord == 1) { // Center align
    return width / 2;
  } else if (x_coord == 2) { // Right align
    return width;
  }
  return 1; // Left align
}

int UI::resolve_y_start(int y_coord) {
  if (y_coord == 1) { // Middle align
    return height / 2;
  } else if (y_coord == 2) { // Bottom align
    return height;
  }
  return 1; // Default fallback
}

int UI::resolve_x_cur(int x_coord, int x_start, int max, Print_Block &block) {
  if (x_coord == 2) {
    return x_start - max - block.x_offset;
  } else if (x_coord == 1) {
    return x_start - (max / 2) - block.x_offset;
  }
  return x_start;
}

int UI::resolve_y_cur(int y_coord, int y_start, int max, Print_Block &block) {
  if (y_coord == 2) {
    return y_start - max - block.y_offset;
  } else if (y_coord == 1) {
    return y_start - (max / 2) + block.y_offset;
  }
  return y_start + block.y_offset;
}

int UI::max_length(const std::vector<std::string> &lines) {
  int max = 0;
  for (const auto &line : lines) {
    if (max < line.length()) {
      max = line.length();
    }
  }
  return max;
}
void UI::align_text(std::string &line, int max, Text_Align align,
                    int x_offset) {
  if (align == Text_Align::Left) {
    std::string fill_left(x_offset, ' ');
    std::string fill_right(max - line.length(), ' ');
    line = fill_left + line + fill_right;
  } else if (align == Text_Align::Center) {
    int total_pad = max - line.length();
    std::string fill_left((total_pad / 2) + x_offset, ' ');
    std::string fill_right(total_pad - (total_pad / 2), ' ');
    line = fill_left + line + fill_right;
  } else if (align == Text_Align::Right) {
    std::string fill_left(x_offset + (max - line.length()), ' ');
    std::string fill_right(0, ' ');
    line = fill_left + line + fill_right;
  }
}

void UI::print(const std::string text, Print_COORD coord, Text_Align t_align,
               int x_offset, int y_offset, Print_Type type) {
  render_queue[coord].push_back(
      Print_Block{std::move(text), type, t_align, x_offset, y_offset});
}
