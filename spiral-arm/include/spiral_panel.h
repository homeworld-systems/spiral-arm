# include <spiral_event.h>

# ifndef SPIRAL_PANEL_H

# define SPIRAL_PANEL_H

namespace spiral {

    struct UIStyle {

        Color lineColor;

        Color backgroundColor;

        int outlineWeight;
        Color outlineColor;

        int shadowDistance;
        Color shadowColor;

    };

    struct UIElement {

        int width;
        int height;
        UIStyle style;

        public:
        UIElement (int w, int h) : width(w), height(h) {}

    };

    struct Panel : public UIElement {

        public:
        Panel (int w, int h) : UIElement(w, h) {}

    };

    struct Text : public UIElement {

        const char* text;

    };

    struct Options : public UIElement {

    };

    void AddPanel (spiral::Panel panel, spiral::Window* window);


}

# endif