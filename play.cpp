#include "include/all_building.h"
#include "include/all_update.h"
#include "include/all_view.h"
#include "include/game_data.h"
#include "include/palette.h"
#include "include/ui.h"
#include <cctype>
#include <conio.h>
#include <memory>
#include <vector>
using namespace std;

int main() {
  UI::init();
  cur_theme.set_theme(UI::Print_Type::Default);
  game::avai_building.push_back(make_unique<House>());
  game::build_slots = std::vector<std::queue<std::unique_ptr<Building>>>(2);
  game::view_stack.push_back(std::make_unique<Home_View>());

  UI::render_frame();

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

    UI::render_frame();
  } while (game::choice != 'q');
  UI::show_cursor();
}
