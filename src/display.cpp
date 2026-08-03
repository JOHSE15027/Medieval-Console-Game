#include "../include/display.h"
#include "ui.h"
#include <format>
#include <memory>
#include <sstream>
#include <string>

void Display::home() {

  UI::set_font(L"Cascadia Code", 22, FW_BOLD);
  UI::set_default_bg_color(UI::Pal::Shadow);
  std::string resources =
      "Population: " + std::format("{:.2f}", game::population) +
      "   Pop cap: " + std::format("{:.2f}", game::pop_cap) +
      "\nMoney: " + std::format("{:.2f}", game::money) + "\nBuildings Built " +
      std::to_string(game::buildings.size());
  std::string actions =
      " n -> Next Turn\n b -> Build\n c -> Change growth\n q -> Quit";
  UI::set_color(UI::Pal::RoyalGold, UI::Pal::BloodRed);
  UI::printl(resources);
  UI::set_color(UI::Pal::Epic, UI::Pal::Parchment);
  UI::printr(actions, 0, -2);
  UI::set_cursor_pos(2, 20);
}
void Display::buildings_built(std::vector<Building *> built) {
  std::stringstream ss;
  for (const auto &b : built) {
    ss << *b;
    ss << "\n";
  }
  std::string builts = "Building finished:\n" + ss.str();
  UI::printc(builts, 0, -1);
};
