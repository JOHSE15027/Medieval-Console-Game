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
  inline static Font cur_theme_font;
  inline static std::unordered_map<Print_Type, Color> cur_theme_color;
  inline static StyleCode cur_mod;

private:
  Font theme_font;
  std::unordered_map<Print_Type, Color> theme_color_map;
  Print_Type cur_type;

public:
  Theme();
  Theme(Font &font);
  Theme(const std::unordered_map<Print_Type, Color> &map,
        const Font &font = {L"Cascadia Code", 22, FW_BOLD});

  const Color &get_color(Print_Type type) const;

  bool set_theme_font();
  bool set_theme_colour(Print_Type type);
  bool set_theme(Print_Type type);
};

inline const std::unordered_map<Print_Type, Color> color_map_default = {
    // Standard terminal text (Render Time, CLI prompt, general stats)
    {Print_Type::Default,
     {.fg = {.r = 220, .g = 220, .b = 220},
      .bg = {.r = 12, .g = 10, .b = 15},
      .style_code = {}}},

    // Top-Left Bar (Population / Money / Buildings Built) -> Dark Crimson BG +
    // Gold Text
    {Print_Type::Resource,
     {.fg = {.r = 225, .g = 180, .b = 35},
      .bg = {.r = 100, .g = 10, .b = 0},
      .style_code = font_mod_map.at("bold")}},

    // Bottom-Right Action Menu (n -> Next Turn, etc.) -> Soft Parchment BG +
    // Purple Text
    {Print_Type::Action,
     {.fg = {.r = 120, .g = 70, .b = 210},
      .bg = {.r = 235, .g = 215, .b = 172},
      .style_code = {}}},

    // Highlighted Menu Selection (b -> Build) -> Vibrant Blue BG + Gold Text
    {Print_Type::Selected,
     {.fg = {.r = 225, .g = 180, .b = 35},
      .bg = {.r = 25, .g = 100, .b = 210},
      .style_code = font_mod_map.at("bold")}},

    // Central Popups (Building finished notification) -> Soft Parchment BG +
    // Vibrant Purple Text
    {Print_Type::Notification,
     {.fg = {.r = 148, .g = 76, .b = 230},
      .bg = {.r = 235, .g = 215, .b = 172},
      .style_code = font_mod_map.at("bold")}},

    // Critical Alerts / Errors
    {Print_Type::Warning,
     {.fg = {.r = 230, .g = 40, .b = 40},
      .bg = {.r = 12, .g = 10, .b = 15},
      .style_code = font_mod_map.at("bold")}},

    // Inactive / Disabled items
    {Print_Type::Disabled,
     {.fg = {.r = 110, .g = 110, .b = 110},
      .bg = {.r = 12, .g = 10, .b = 15},
      .style_code = font_mod_map.at("dim")}}};

inline Theme cur_theme(color_map_default);
