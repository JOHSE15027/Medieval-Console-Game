#include "include/build_view.h"
#include "include/buildings.h"
#include "include/display.h"
#include "include/game_data.h"
#include "include/home_view.h"
#include "include/ui.h"
#include "include/view.h"
#include <cctype>
#include <conio.h>
#include <memory>
#include <vector>
using namespace std;

int main() {
  UI::init();
  UI::set_font(L"Cascadia Code", 22, FW_BOLD);
  game::avai_building.push_back(make_unique<House>());
  game::build_slots = std::vector<std::queue<std::unique_ptr<Building>>>(3);
  game::view_stack.push_back(std::make_unique<Home_View>());

  UI::render();

  do {

    int key = _getch();
    if (key == 224 || key == 0) {
      int arrowkey = _getch();
      if (arrowkey == 72) {
        game::sel_action--;
      } else if (arrowkey == 80) {
        game::sel_action++;
      }
    } else {
      char action;
      if (key == '\r')
        action = game::action_char;
      else
        action = tolower(key);

      // Send input ONLY to the active (top-most) view
      if (!game::view_stack.empty()) {
        game::view_stack.back()->handle_action(action);
      }
    }

    UI::render();
  } while (game::choice != 'q');
  UI::show_cursor();
}
