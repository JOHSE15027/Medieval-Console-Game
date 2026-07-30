#pragma once
#include "buildings.h"
#include <memory>
#include <vector>
using namespace std;

class Building;

namespace game {
inline double population = 1000;
inline double pop_cap = 1500;
inline double growth = 5;
inline char choice = 'q';
inline int int_choice = 0;
inline double money = 1000;
inline double production = population / 10.0;
inline double tax = 5;
inline int counter = 0;

inline vector<unique_ptr<Building>> avai_building;
inline vector<unique_ptr<Building>> buildings;
} // namespace game
