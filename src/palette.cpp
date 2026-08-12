#include "../include/palette.h"
#include "ui.h"
#include <sstream>

Theme::Theme()
    : theme_font({L"Cascadia Code", 22, FW_BOLD}),
      cur_type(UI::Print_Type::Disabled) {}
Theme::Theme(Font &font) : theme_font(font) {}
Theme::Theme(const std::unordered_map<Print_Type, Color> &map, const Font &font)
    : theme_font(font), theme_color_map(map),
      cur_type(UI::Print_Type::Disabled) {}

const Color &Theme::get_color(Print_Type type) const {
  auto it = theme_color_map.find(type);
  if (it == theme_color_map.end()) {
    // Fallback default color (White on Black) if type is unmapped
    static Color fallback{{255, 255, 255}, {0, 0, 0}, {}};
    return fallback;
  }
  return it->second;
}

bool Theme::set_theme_font() {
  if (cur_theme_font.font_name == theme_font.font_name &&
      cur_theme_font.font_height == theme_font.font_height &&
      cur_theme_font.font_weight == theme_font.font_weight) {
    return false;
  }
  UI::set_font(theme_font);
  cur_theme_font = theme_font;
  return true;
}

bool Theme::set_theme_colour(Print_Type type) {
  if (cur_type == type) {
    return false;
  } else if (cur_theme_color != this->theme_color_map) {
    cur_theme_color = this->theme_color_map;
  }
  std::stringstream ss;
  cur_type = type;
  Color c = get_color(type);
  ss << "\x1b[38;2;" << (int)c.fg.r << ";" << (int)c.fg.g << ";" << (int)c.fg.b
     << "m"
     << "\x1b[48;2;" << (int)c.bg.r << ";" << (int)c.bg.g << ";" << (int)c.bg.b
     << "m";
  if (cur_mod.enable != c.style_code.enable) {
    ss << cur_mod.disable;
    cur_mod = c.style_code;
    ss << cur_mod.enable;
  }
  UI::render_buffer << ss.str();
  return true;
}

bool Theme::set_theme(Print_Type type) {
  int flag = 0;
  if (!set_theme_font()) {
    flag++;
  }
  if (!set_theme_colour(type)) {
    flag++;
  }
  if (flag == 0) {
    return true;
  }
  return false;
}
