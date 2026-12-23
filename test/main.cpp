# include <spiral_main.h>
# include <spiral_scene.h>
# include <spiral_graphics.h>
# include <spiral_event.h>

# include <cstdio>
# include <iostream>

namespace mainmenu {

    void scr_frame (spiral::Window* window) {

    }

    void scr_tick (spiral::Window* window) {

    }

    void scr_init (spiral::Window* window) {

        spiral::Clear(spiral::COLOR_MAGENTA, window);

    }
}

namespace chapter2 {

    void scr_frame (spiral::Window* window) {

    }

    void scr_tick (spiral::Window* window) {

    }

    void scr_init (spiral::Window* window) {
        spiral::Clear(spiral::COLOR_CYAN, window);
    }

}

namespace chapter1 {

    namespace scene_test {

        void scr_init (spiral::Window* window) {
            
        }

        void scr_chapterswitch (void* data, spiral::Window* window) {
            
            spiral::SwitchChapter(chapter2::scr_init, chapter2::scr_frame, chapter2::scr_tick, window);
            std::cout << "SDL KEY: " << *(uint32_t*)data << "\n";

        }

    }

    void scr_init (spiral::Window* window) {

        spiral::Camera* camera;
        spiral::Scene* scene_test;
        spiral::Sprite* chara = new spiral::Sprite(spiral::SolidImage(20, 20, spiral::COLOR_BLUE), 0, 0);


        // const uint8_t data[] = {
        //     'A', 'N', 'A', '\x07',
        //     4, 4, 0, 0,
        //     '\x00', '\x00', '\x00', '\x00',
        //     '\x00', '\x01', '\x01', '\x00',
        //     '\x00', '\x01', '\x01', '\x00',
        //     '\x00', '\x00', '\x00', '\x00',
        //     '\x00', '\x00', '\x00', '\x00', '\x00', '\x00', '\x00', '\x00',
        //     '\x00', '\x00', '\x01', '\x00', '\x01', '\x00', '\x00', '\x00',
        //     '\x00', '\x00', '\x01', '\x00', '\x01', '\x00', '\x00', '\x00',
        //     '\x00', '\x00', '\x00', '\x00', '\x00', '\x00', '\x00', '\x00',
        //     'N', 'O', 'E', 'L'
        // };


        spiral::Map* map = new spiral::Map(spiral::LoadMapFromSource("../test/miscellaneous/test.star0"));


        //spiral::LoadScene(scene_test, "res/scenes/scene_test.star_rm");
        spiral::CreateScene(scene_test, 4, 4, map, chapter1::scene_test::scr_init);
        spiral::SetScene(scene_test, window);

        spiral::InitCamera(camera, 320, 240, window);
        spiral::AddPlayer(chara, window);

        spiral::Clear(spiral::COLOR_MAGENTA, window);

        spiral::AddTrigger(spiral::Event::EVENT_KEYDOWN, chapter1::scene_test::scr_chapterswitch, window);

    }

    void scr_frame (spiral::Window* window) {

    }

    void scr_tick (spiral::Window* window) {

    }

    void scr_end (spiral::Window* window) {

    }

}

int main () {

    spiral::Window* window;
    spiral::InitWindow(window, 320, 240, 6, "SPIRAL ARM TEST");
    spiral::Image* tilemap = spiral::LoadFromSource("C://Users/Administrator/Documents/GitHub/spiral-arm/test/miscellaneous/tilemap.png");
    int num;
    spiral::Image** tiles = spiral::Subdivide(tilemap, num, 0, 0, 20, 20);
    spiral::LoadTileData(tiles, num, window);
    spiral::DestroyImage(tilemap);
    spiral::SwitchChapter(mainmenu::scr_init, mainmenu::scr_frame, mainmenu::scr_tick, window);
    spiral::SwitchChapter(chapter1::scr_init, chapter1::scr_frame, chapter1::scr_tick, window);
    spiral::Start(window);

    return 0;

}