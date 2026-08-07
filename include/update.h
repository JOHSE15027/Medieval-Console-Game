#pragma once

class Update {
public:
  virtual ~Update() = default;
  virtual void game_action() = 0;
};
