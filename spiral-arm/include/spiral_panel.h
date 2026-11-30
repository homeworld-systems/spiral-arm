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

        int x;
        int y;
        int width;
        int height;
        UIStyle style;

        public:
        UIElement (int h, int k, int w, int e) : x(h), y(k), width(w), height(e), style({
            0xFFFFFFFF,
            0xFF000000,
            2, 0xFFFFFFFF,
            0, 0x00000000
        }) {}

    };

    struct Panel : public UIElement {

        public:
        Panel (int h, int k, int w, int e) : UIElement(h, k, w, e) {}

    };

    struct Text : public UIElement {

        const char* text;

    };

    struct Options : public UIElement {

    };

    void AddPanel (spiral::Panel panel, spiral::Window* window);


}

# endif