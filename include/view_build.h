
#include "view_base.h"

class Build_View : public View {
public:
  void draw() override;
  bool handle_action(char action) override;
};
