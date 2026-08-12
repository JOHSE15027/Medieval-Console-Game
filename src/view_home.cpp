#include "../include/view_home.h"
#include "../include/display.h"
#include "../include/game_data.h"
#include "../include/ui.h"
#include "../include/update_turn.h"
#include "../include/view_build.h"

#include <format>
#include <memory>
#include <string>

void Home_View::draw() {
  // ... Put the UI::printl code from Display::home() here ...
  std::string resources =
      "Population: " + std::format("{:.2f}", game::population) +
      "    Pop cap: " + std::format("{:.2f}", game::pop_cap) +
      "\nMoney: " + std::format("{:.2f}", game::money) + "\nBuildings Built " +
      std::to_string(game::buildings.size()) +
      "\nTurns :" + std::to_string(game::counter);
  std::string actions = " n -> Next Turn\n b -> Build\n c -> Change growth\n"
                        " r -> Refresh\n q -> Quit";
  UI::print(resources, UI::Print_COORD::TopLeft, UI::Text_Align::Left, 0, 0,
            UI::Print_Type::Resource);
  UI::print(actions, UI::Print_COORD::BottomRight, UI::Text_Align::Left, 0, 0,
            UI::Print_Type::Action);
  if (!game::just_built.empty()) {
    Display::buildings_built(game::just_built);
    game::just_built.clear();
  }
  UI::set_cursor_pos(2, 20);
}

bool Home_View ::handle_action(char action) {
  switch (action) {
  case 'n':
    game::update_stack.push_back(std::make_unique<Turn_Update>());
    return true;
  case 'b':
    // Push the BuildMenu on top of the screen!
    game::view_stack.push_back(std::make_unique<Build_View>());
    return true;
  case 'r':
    UI::update_dimensions();
    return true;
  case 'q':
    game::choice = 'q';
    return true;
  }
  return false;
}
