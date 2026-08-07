#include <ui.h>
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
