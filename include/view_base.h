#pragma once

class View {
public:
  virtual ~View() = default;

  // Pushes all UI text/colors for this view to the UI::render_buffer
  virtual void draw() = 0;

  // Processes input. Returns true if the action was handled, false otherwise.
  virtual bool handle_action(char action) = 0;
};
