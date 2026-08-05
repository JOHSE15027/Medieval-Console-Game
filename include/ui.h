#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <cstdint>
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

struct RGB {
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;
};

inline RGB default_bg_color = {0, 0, 0}; // Track the global background color

// ============================================================================
// MEDIEVAL COLOR PALETTE
// ============================================================================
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

void init();
void clearscreen();
void refresh(); // refresh() -> refreshs the console, csbi, width, and height.
void set_cursor_pos(int x, int y);

void set_default_bg_color(RGB bg);
void set_color(RGB fg, RGB bg = default_bg_color, char temp = 'n');
void reset_color();

bool set_font(const wchar_t *font_name, short font_height = 20,
              short font_weight = FW_NORMAL);

void printr(const std::string text, int x_offset = 0, int y_offset = 0,
            char type = 'd');
void printl(const std::string text, int x_offset = 0, int y_offset = 0,
            char type = 'd');
void printc(const std::string text, int x_offset = 0, int y_offset = 0,
            char type = 'd');
} // namespace UI
