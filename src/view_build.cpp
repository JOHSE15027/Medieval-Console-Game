
#include "../include/view_build.h"
#include "../include/building_base.h"
#include "../include/game_data.h"
#include "../include/ui.h"

#include <sstream>

void Build_View::draw() {
  std::stringstream ss;

  UI::print("What do you want to build?", UI::MiddleCenter,
            UI::Text_Align::Center);
  for (int i = 0; i < game::avai_building.size(); i++) {
    (*game::avai_building[i]).setProperties();
    ss << ' ' << i + 1 << ". " << *game::avai_building[i] << '\n';
  }
  UI::print(ss.str(), UI::Print_COORD::MiddleCenter, UI::Text_Align::Center, 0,
            0, UI::Print_Type::Action);
}

bool Build_View ::handle_action(char action) {
  switch (action) {
  case '1':
    game::build_queue.push(std::make_unique<House>());
    // Close the menu by popping itself off the stack
    game::view_stack.pop_back();
    return true;
  case 'x':
    game::view_stack.pop_back();
    return true;
  default:
    game::view_stack.pop_back();
    return false;
  }
  return false;
}
