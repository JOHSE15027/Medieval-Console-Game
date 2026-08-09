#pragma once

#include "view_base.h"

class Home_View : public View {
public:
  void draw() override;
  bool handle_action(char action) override;
};
