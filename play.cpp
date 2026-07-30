#include "include/buildings.h"
#include "include/game_data.h"
#include <iostream>
#include <memory>
#include <ostream>
#include <vector>
using namespace std;

int main() {
  game::avai_building.push_back(make_unique<House>());
  game::pop_cap -= 250;

  do {
    cout << "Enter Your Choice. \n n for next Turn \n c for change growth \n "
            "b for buildings \n q for quit \n\n";
    cin >> game::choice;
    switch (game::choice) {
    case 'n':
      game::population =
          game::population + (game::population * (game::growth / 100));
      game::counter++;
      if (game::population > game::pop_cap) {
        game::population = game::pop_cap;
      }
      cout << "Population: " << game::population
           << "\tNo. of Turns: " << game::counter << "\n\n\n";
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
        game::buildings.push_back(make_unique<House>());
        break;
      }
      break;
    default:
      cout << "Wrong choice";
    }
  } while (game::choice != 'q');
}
