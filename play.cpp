#include "include/buildings.h"
#include "include/display.h"
#include "include/game_data.h"
#include "include/turn_func.h"
#include "include/ui.h"
#include <iostream>
#include <memory>
#include <ostream>
#include <vector>
using namespace std;

int main() {
  UI::init();
  game::avai_building.push_back(make_unique<House>());
  game::build_slots = std::vector<std::queue<std::unique_ptr<Building>>>(3);

  do {
    Display::home();
    cin >> game::choice;
    switch (game::choice) {
    case 'n':
      turn();
      Display::home();
      break;
    case 'c':
      cout << "Enter a new Growth:";
      cin >> game::growth;
      break;
    case 'b':
      cout << "What do you want to build?" << endl;
      for (int i = 0; i < game::avai_building.size(); i++) {
        cout << i + 1 << ". " << *game::avai_building[i] << endl;
      }
      cin >> game::int_choice;
      switch (game::int_choice) {
      case 1:
        game::build_queue.push(make_unique<House>());
        break;
      default:
        cout << "Invalid Choice";
      }
      break;
    default:
      cout << "Wrong choice";
    }
  } while (game::choice != 'q');
}
