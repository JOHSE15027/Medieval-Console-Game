#include "../include/display.h"
#include "../include/palette.h"
#include "game_data.h"
#include "ui.h"
#include <format>
#include <sstream>
#include <string>

/*
void Display::home() {

  game::sel_action = game::sel_action % (game::max_action + 1);
  if (game::sel_action == 0)
    game::sel_action++;
  UI::set_font(L"Cascadia Code", 22, FW_BOLD);
  UI::set_default_bg_color(Pal::Shadow);
  std::string resources =
      "Population: " + std::format("{:.2f}", game::population) +
      "   Pop cap: " + std::format("{:.2f}", game::pop_cap) +
      "\nMoney: " + std::format("{:.2f}", game::money) + "\nBuildings Built " +
      std::to_string(game::buildings.size());
  std::string actions = " n -> Next Turn\n b -> Build\n c -> Change growth\n"
                        " r -> Refresh\n q -> Quit";
  UI::set_color(Pal::RoyalGold, Pal::BloodRed);
  UI::printl(resources);
  UI::set_color(Pal::Epic, Pal::Parchment);
  UI::printr(actions, 0, -2, 'a');
  if (!game::just_built.empty()) {
    buildings_built(game::just_built);
    game::just_built.clear();
  }
  UI::set_cursor_pos(2, 20);
  game::max_action = game::cur_action;
  game::cur_action = 0;
} */

void Display::buildings_built(std::vector<Building *> built) {
  std::stringstream ss;
  for (const auto &b : built) {
    ss << *b;
    ss << "\n";
  }
  std::string builts = "Building finished:\n" + ss.str();
  UI::print(builts, UI::Print_COORD::MiddleCenter, UI::Text_Align::Center, 0, 0,
            UI::Print_Type::Notification);
};
