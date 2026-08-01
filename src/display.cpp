#include "../include/display.h"
#include <string>

void Display::home() {

  UI::set_font(L"Cascadia Code", 22, FW_BOLD);
  UI::set_default_bg_color(UI::Pal::Shadow);
  std::string resorces = "Population: " + std::to_string(game::population) +
                         "   Pop cap: " + std::to_string(game::pop_cap) +
                         "\nMoney: " + std::to_string(game::money) +
                         "\nBuildings Built " +
                         std::to_string(game::buildings.size());
  UI::printl(resorces);
}
