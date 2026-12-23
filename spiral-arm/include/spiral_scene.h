# include <spiral_main.h>
# include <spiral_graphics.h>

# ifndef SPIRAL_SCENE_H

# define SPIRAL_SCENE_H

namespace spiral {

    struct Map {

        const int width;
        const int height;

        uint16_t* tiles;
        uint8_t* terrain;
        
        Map (const int w, const int h) : width(w), height(h) {}

    };

    spiral::Map GenerateMap (const uint8_t* bytes);
    spiral::Map LoadMapFromSource (const char* src);

    // it's time to make a scene.
    void CreateScene (spiral::Scene* &scene, int width, int height, spiral::Map* map, void (*init)(spiral::Window*));
    void DestroyScene (spiral::Scene* &scene);

    void SetScene (spiral::Scene* &scene, spiral::Window* window);

    void DestroySprite (spiral::Sprite* &sprite);
 
    void AddSprite (spiral::Sprite* sprite, spiral::Scene* scene);
    void SetMap (spiral::Map* map, spiral::Scene* scene);
    void AddPlayer (spiral::Sprite* sprite, spiral::Window* window);

    class Scene {

        private:

        int state;
        int width;
        int height;

        void (*scene_init)(spiral::Window*);

        Map* map;
        std::vector<Sprite*> sprites;

        Scene (int w, int h, Map* m, void (*init)(spiral::Window*)) : width(w), height(h), map(m), scene_init(init) {}

        friend bool spiral::Window::update ();
        friend void spiral::CreateScene (spiral::Scene* &scene, int width, int height, spiral::Map* map, void (*init)(spiral::Window*));
        friend void spiral::SetScene (spiral::Scene* &scene, spiral::Window* window);
        friend void spiral::AddPlayer (spiral::Sprite* sprite, spiral::Window* window);
        friend void spiral::AddSprite (spiral::Sprite* sprite, spiral::Scene* scene);

    };

    class Sprite {

        public:
        Image* texture;
        int x;
        int y;

        // std::optional<Collision> collision;
        // std::optional<Statistics> stats;

        Sprite (Image* t, int h, int k) : texture(t), x(h), y(k) {}

    };

}

# endif