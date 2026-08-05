#include "include/buildings.h"
#include "include/display.h"
#include "include/game_data.h"
#include "include/turn_func.h"
#include "include/ui.h"
#include <cctype>
#include <conio.h>
#include <iostream>
#include <memory>
#include <ostream>
#include <vector>
using namespace std;

void game_action(char action) {
  switch (action) {
  case 'n':
    turn();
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
    game::char_choice = _getch();
    switch (game::char_choice) {
    case '1':
      game::build_queue.push(make_unique<House>());
      break;
    default:
      cout << "Invalid Choice";
    }
    Display::home();
    break;
  case 'r':
    Display::home();
    break;
  case 'q':
    UI::printc("Confirm Quit by pressing q?", 0, -1);
    game::choice = _getch();
    break;
  default:
    cout << "Wrong choice";
  }
}

int main() {
  UI::init();
  game::avai_building.push_back(make_unique<House>());
  game::build_slots = std::vector<std::queue<std::unique_ptr<Building>>>(3);

  Display::home();
  do {
    int key = _getch();
    if (key == 224 || key == 0) {
      int arrowkey = _getch();
      if (arrowkey == 72) {
        game::sel_action--;
      } else if (arrowkey == 80) {
        game::sel_action++;
      }
      Display::home();
      continue;
    }

    if (key == '\r') {
      game_action(game::action_char);
      continue;
    }

    char action = tolower(key);

    game_action(action);
  } while (game::choice != 'q');
}
