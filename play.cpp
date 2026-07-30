#include <iostream>
#include <memory>
#include <ostream>
#include <vector>
using namespace std;

class Building;

namespace game {
double population = 1000;
double pop_cap = 1500;
double growth = 5;
char choice = 'q';
int int_choice = 0;
double money = 1000;
double production = population / 10.0;
double tax = 5;
int counter = 0;
vector<unique_ptr<Building>> avai_building;
vector<unique_ptr<Building>> buildings;
} // namespace game

class Building {
  double cost;
  double profit; // Negative value means upkeep
  int time_to_build;

public:
  Building() : cost(0), profit(0), time_to_build(1) {}
  Building(double c, double p, int t) : cost(c), profit(p), time_to_build(t) {
    if (time_to_build < 1) {
      time_to_build = 1;
    }
  }
  virtual ~Building() = default;
  virtual double getCost() const { return cost; }
  virtual double getProfit() const { return profit; }
  virtual int getTime() const { return time_to_build; }
  virtual void setCost(double c) { cost = c; }
  virtual void setProfit(double p) { profit = p; }
  virtual void setTime(int t) { time_to_build = t; }
  virtual int getCount() const = 0;
  virtual int getLevel() const = 0;
  virtual void build() = 0;
  virtual void setProperties() = 0;
  virtual void print(std::ostream &os) const {
    os << "Building"; // Default base output
  }

  friend std::ostream &operator<<(std::ostream &os, const Building &b) {
    b.print(os);
    return os;
  }
};

class House : public Building {
  static int count;
  static int level;
  int pop_per_house;

public:
  House() : Building() { setProperties(); }
  House(double c, double p, int t) : Building(c, p, t) {
    pop_per_house = level * 250;
    build();
  }
  int getCount() const override { return count; }
  int getLevel() const override { return level; }
  void setProperties() override {
    setCost(game::population / 10);
    setProfit(0);
    setTime(level);
    pop_per_house = level * 250;
    build();
  }
  void build() override { game::pop_cap += pop_per_house; }
  void print(std::ostream &os) const override {
    os << "Name: House\t Cost: " << getCost()
       << "\t Pop cap increase: " << pop_per_house;
  }
  // friend ostream &operator<<(ostream &os, House &h);
};
int House::count = -1;
int House::level = 1;

// ostream &operator<<(ostream &os, House &h) {
//   os << "Name: House" << "\t Cost: " << h.getCost()
//      << "\t Pop cap increase: " << h.pop_per_house;
//   return os;
// }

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
