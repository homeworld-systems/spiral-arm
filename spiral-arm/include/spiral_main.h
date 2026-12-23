# ifndef SPIRAL_MAIN_H

# define SPIRAL_MAIN_H

# include <vector>
# include <unordered_map>
# include <optional>

# include <SDL3/SDL.h>
# include <SDL3/SDL_render.h>

# include <spiral_graphics.h>
# include <spiral_event.h>

namespace spiral {

    // Forward declarations because SPIRAL_MAIN_H should never reference other Spiral Arm files

    class Window;
    class Camera;
    class Scene;
    class Sprite;
    enum class Event;
    struct EventTrigger;

    // End forward declarations

    typedef uint32_t Color;

    void InitWindow (spiral::Window* &window, int width, int height, int scale, const char* name);
    
    void LoadTileData (spiral::Image** tilemap, int number, spiral::Window* window);

    class Window {

        private:
        int width;
        int height;
        int scale;
        const char* name;

        spiral::Color* buffer;
        SDL_Window* __window;
        SDL_Renderer* __renderer;
        SDL_Texture* __texture;

        std::vector<spiral::EventTrigger> event_triggers;
        std::unordered_multimap<spiral::Event, void*> event_queue;

        /* Data loaded on game start. 
         * Should be deleted on termination.
         */
        spiral::Image** tiledata;
        int tilecount;

        public:
        std::optional<spiral::Scene*> scene;
        std::optional<spiral::Camera*> camera;
        std::vector<spiral::Sprite*> players;

        bool update ();
        void preloadData ();
        void tick ();
        void gracefulExit ();

        void (*chapter_init)(spiral::Window*);
        void (*chapter_frame)(spiral::Window*);
        void (*chapter_tick)(spiral::Window*);

        private:
        Window (int w, int h, int s, const char* n) : width(w), height(h), scale(s), name(n) {}

        friend void AddTrigger (spiral::Event e, void (*callback)(void*, spiral::Window*), spiral::Window* window);
        friend void InitWindow (spiral::Window* &window, int width, int height, int scale, const char* name);
        friend void Clear (spiral::Color color, spiral::Window* window);
        friend void DrawPixel (int x, int y, spiral::Color color, spiral::Window* window);
        friend void DrawRectangle (int x, int y, int w, int h, spiral::Color color, spiral::Window* window);
        friend const void Blit (int x, int y, spiral::Image* image, bool transparency, spiral::Window* window);

        friend void LoadTileData (spiral::Image** tilemap, int number, spiral::Window* window);

    };

    void Clear (spiral::Color color, spiral::Window* window);
    void DrawPixel (int x, int y, spiral::Color color, spiral::Window* window);
    void DrawRectangle (int x, int y, int w, int h, spiral::Color color, spiral::Window* window);
    const void Blit (int x, int y, spiral::Image* image, bool transparency, spiral::Window* window);

    void InitCamera (spiral::Camera* &camera, int w, int h, spiral::Window* window);

    class Camera {

        private:
        int scene_x;
        int scene_y;
        int view_width;
        int view_height;

        private:
        spiral::Scene* scene;

        friend void spiral::InitCamera (spiral::Camera* &camera, int w, int h, spiral::Window* window);

    };

    void DestroyCamera (spiral::Camera* &camera);

    void Start (spiral::Window* window);
    void SwitchChapter (void (*chapter_init)(spiral::Window*), void (*chapter_frame)(spiral::Window*), void (*chapter_tick)(spiral::Window*), spiral::Window* window);

    void PrintWarn (const char* msg);
    void PrintInfo (const char* msg);
    void PrintDebug (const char* msg);

}

# endif