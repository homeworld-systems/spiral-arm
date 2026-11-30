# include <spiral_panel.h>

void spiral::AddPanel (spiral::Panel panel, spiral::Window* window) {
    window->panels.push_back(panel);
}