#include "../include/display.h"
#include <string>

void Display::home() {

  UI::set_font(L"Cascadia Code", 22, FW_BOLD);
  UI::set_default_bg_color(UI::Pal::Shadow);
  std::string resources = "Population: " + std::to_string(game::population) +
                          "   Pop cap: " + std::to_string(game::pop_cap) +
                          "\nMoney: " + std::to_string(game::money) +
                          "\nBuildings Built " +
                          std::to_string(game::buildings.size());
  std::string actions =
      "n -> Next Turn\nb -> Build\nc -> Change growth\nq -> Quit";
  UI::set_color(UI::Pal::RoyalGold, UI::Pal::BloodRed);
  UI::printl(resources);
  UI::set_color(UI::Pal::Epic, UI::Pal::Parchment);
  UI::printr(actions, 0, -2);
  UI::set_cursor_pos(2, 20);
}
