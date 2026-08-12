#include "../include/building_base.h"
#include "../include/game_data.h"

int House::count = 0;
int House::level = 1;

Building::Building() : cost(0), profit(0), time_to_build(1) {}
Building::Building(double c, double p, int t)
    : cost(c), profit(p), time_to_build(t) {
  if (time_to_build < 1) {
    time_to_build = 1;
  }
}
double Building::getCost() const { return cost; }
double Building::getProfit() const { return profit; }
int Building::getTime() const { return time_to_build; }
void Building::setCost(double c) { cost = c; }
void Building::setProfit(double p) { profit = p; }
void Building::setTime(int t) { time_to_build = t; }
void Building::print(std::ostream &os) const {
  os << "Building"; // Default base output
}

std::ostream &operator<<(std::ostream &os, const Building &b) {
  b.print(os);
  return os;
}

House::House() : Building() {
  House::setProperties();
  game::money -= getCost();
}
House::House(double c, double p, int t) : Building(c, p, t) {
  pop_per_house = level * 250;
  build();
}
int House::getCount() const { return count; }
int House::getLevel() const { return level; }
void House::setProperties() {
  setCost((game::population / 10) + (game::buildings.size() * 2));
  setProfit(0);
  setTime(level);
  pop_per_house =
      (level * 250) * (1 + ((game::population / game::pop_cap) * 0.4));
}
void House::update_build() {
  if (getTime() != 0) {
    setTime(getTime() - 1);
    if (getTime() == 0) {
      build();
    }
  }
}
void House::build() { game::pop_cap += pop_per_house; }
void House::print(std::ostream &os) const {
  os << "Name: House  Cost: " << getCost()
     << "  Pop cap increase: " << pop_per_house;
}
