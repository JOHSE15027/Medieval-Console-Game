#include "../include/turn_func.h"
#include "../include/display.h"
#include "../include/game_data.h"
#include "buildings.h"
#include <memory>
#include <queue>
#include <vector>

void update_building() {
  if (!game::build_queue.empty()) {
    for (std::queue<unique_ptr<Building>> &q : game::build_slots) {
      if (q.empty()) {
        q.push(std::move(game::build_queue.front()));
        game::build_queue.pop();
      }
      if (game::build_queue.empty()) {
        break;
      }
    }
  }

  std::vector<Building *> built;
  for (std::queue<unique_ptr<Building>> &q : game::build_slots) {
    if (!q.empty()) {
      q.front()->update_build();
      if (q.front()->getTime() == 0) {
        built.push_back(q.front().get());
        game::buildings.push_back(std::move(q.front()));
        q.pop();
      }
    }
  }
  if (!built.empty()) {
    Display::buildings_built(built);
  }
}

void update_population() {
  game::population =
      game::population + (game::population * (game::growth / 100));
  if (game::population > game::pop_cap) {
    game::population = game::pop_cap;
  }
}

void update_money() {
  game::production = game::population / 10;
  game::money += (((game::tax / 100.0) * game::population) + game::production);
}

void turn() {
  Display::home();
  update_building();
  update_population();
  update_money();
  game::counter++;
}
