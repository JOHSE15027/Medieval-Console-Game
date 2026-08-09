#pragma once
#include "building_base.h"
#include "ui.h"
#include "update_base.h"
#include "view_base.h"
#include <memory>
#include <queue>
#include <vector>
using namespace std;

class Building;
class View;
class Update;

namespace game {
inline double population = 1000;
inline double pop_cap = 1500;
inline double growth = 5;
inline char choice = 'r';
inline char char_choice = '0';
inline double money = 1000;
inline double production = population / 10.0;
inline double tax = 5;
inline int counter = 0;
inline int cur_action = 0;
inline int sel_action = 0;
inline int max_action = 0;
inline char action_char = 'r';

inline UI::RGB cur_fg;
inline UI::RGB cur_bg;

inline std::vector<std::unique_ptr<View>> view_stack;
inline std::vector<std::unique_ptr<Update>> update_stack;
inline vector<unique_ptr<Building>> avai_building;
inline vector<unique_ptr<Building>> buildings;
inline queue<unique_ptr<Building>> build_queue;
inline vector<queue<unique_ptr<Building>>> build_slots;
inline vector<Building *> just_built;
} // namespace game
