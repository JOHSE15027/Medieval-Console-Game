#pragma once

#include "buildings.h"
#include "game_data.h"
#include <vector>

namespace Display {
void home();
void buildings_built(std::vector<Building *> built);
} // namespace Display
