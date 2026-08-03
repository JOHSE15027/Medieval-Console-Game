#pragma once

#include "buildings.h"
#include "game_data.h"
#include "ui.h"
#include <memory>
#include <string>
#include <vector>

namespace Display {
void home();
void buildings_built(std::vector<Building *> built);
} // namespace Display
