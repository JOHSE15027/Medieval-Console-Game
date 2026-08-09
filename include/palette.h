#pragma once

#include <ui.h>
#include <unordered_map>
#include <wingdi.h>
using namespace UI;

namespace Pal {

// --- UI Foundations & Backgrounds ---
constexpr RGB Shadow = {12, 10, 15};       // Deep dark background / void
constexpr RGB Obsidian = {25, 25, 30};     // Panel backgrounds / UI frames
constexpr RGB BurntPaper = {160, 130, 90}; // Dim parchment / inactive text
constexpr RGB Parchment = {235, 218,
                           185};   // Standard paper background / primary text
constexpr RGB Iron = {75, 80, 88}; // Borders / muted UI elements
constexpr RGB Steel = {165, 175, 185}; // Bright metal highlight / headers

// --- Stats & Vitals ---
constexpr RGB Crimson = {170, 25, 25};     // Health / Danger / Enemy
constexpr RGB BloodRed = {110, 10, 10};    // Critical damage / Hurt state
constexpr RGB ArcaneBlue = {45, 120, 215}; // Mana / Magic / Intellect
constexpr RGB Emerald = {35, 140, 60};     // Stamina / Poison / Nature
constexpr RGB Ember = {220, 90, 20};       // Fire / Energy / Warning

// --- Currency & Wealth ---
constexpr RGB RoyalGold = {225, 180, 35}; // Coins / High tier text / Royalty
constexpr RGB TarnishedGold = {150, 115, 20}; // Secondary gold / Old coins
constexpr RGB Bronze = {170, 100, 50};        // Copper coins / Basic metal

// --- Item Rarity Spectrum ---
constexpr RGB Common = {180, 180, 180};   // Gray / White
constexpr RGB Uncommon = {50, 180, 80};   // Green
constexpr RGB Rare = {60, 130, 240};      // Blue
constexpr RGB Epic = {150, 60, 220};      // Purple
constexpr RGB Legendary = {245, 140, 20}; // Orange / Amber

} // namespace Pal

inline const std::unordered_map<std::string, StyleCode> font_mod_map = {
    {"bold", {"\x1b[1m", "\x1b[22m"}},
    {"dim", {"\x1b[2m", "\x1b[22m"}},
    {"italic", {"\x1b[3m", "\x1b[23m"}},
    {"underline", {"\x1b[4m", "\x1b[24m"}},
    {"double_line", {"\x1b[21m", "\x1b[24m"}},
    {"blink", {"\x1b[5m", "\x1b[25m"}},
    {"inverse", {"\x1b[7m", "\x1b[27m"}},
    {"hidden", {"\x1b[8m", "\x1b[28m"}},
    {"strikethrough", {"\x1b[9m", "\x1b[29m"}},
    {"overline", {"\x1b[53m", "\x1b[55m"}}};

class Theme {
  static Font cur_font;

private:
  Font theme_font;
  std::unordered_map<print_type, Color> theme_color_map;
  print_type cur_type;

public:
  Theme() : theme_font({L"Cascadia Code", 22, FW_BOLD}) {}
  Theme(const wchar_t *font = L"Cascadia Code") : theme_font(font) {}
  Theme(std::unordered_map<print_type, Color> &map,
        const wchar_t *font = L"Cascadia Code")
      : theme_font(font), theme_color_map(map) {}

  const Color &get_color(print_type type) const {
    auto it = theme_color_map.find(type);
    return it->second;
  }

  bool set_theme_font() {
    if (cur_font.font_name == theme_font.font_name &&
        cur_font.font_height == theme_font.font_height &&
        cur_font.font_weight == theme_font.font_weight) {
      return false;
    }
    UI::set_font(theme_font);
    return true;
  }

  bool set_theme(print_type type) {
    if (cur_type == type) {
      return false;
    }
    cur_type = type;
    Color c = get_color(type);
    set_color(c.fg, c.bg);
    return true;
  }
};
