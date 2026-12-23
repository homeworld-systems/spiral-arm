# include <spiral_scene.h>
# include <cstring>

spiral::Map spiral::GenerateMap (const uint8_t* bytes) {

    const uint8_t open_sesame[4] = {'A', 'N', 'A', '\x07'};
    const uint8_t abracadabra[4] = {'N', 'O', 'E', 'L'};

    if (std::memcmp(open_sesame, bytes, sizeof(open_sesame)) != 0) {
        spiral::PrintWarn("Map data missing proper header. Wrong file?");
        return spiral::Map(0, 0);
    }

    int width = (int)bytes[4];
    int height = (int)bytes[5];
    uint8_t reserved_1 = bytes[6];
    uint8_t reserved_2 = bytes[7];

    uint8_t* terrain = new uint8_t[width * height];
    uint16_t* tiles = new uint16_t[width * height];

    printf("[INFO] Loading tilemap; width: %i, height: %i", width, height);

    const uint8_t* terrain_start = bytes + 8;
    const uint8_t* tiles_start = terrain_start + width * height;
    const uint8_t* footer_start = tiles_start + 2 * width * height;

    std::memcpy(terrain, terrain_start, width * height * sizeof(uint8_t));
    std::memcpy(tiles, tiles_start, width * height * sizeof(uint16_t));

    int footer_matches = std::memcmp(abracadabra, footer_start, sizeof(abracadabra));
    if (footer_matches != 0) {
        spiral::PrintWarn("Map data missing footer!");
        return spiral::Map(0, 0);
    }

    spiral::Map map = spiral::Map(width, height);

    map.terrain = terrain;
    map.tiles = tiles;

    return map;

}

spiral::Map spiral::LoadMapFromSource(const char* src) {

    FILE* file = std::fopen(src, "rb"); // r = read-only, b = binary
    if (!file) {
        spiral::PrintWarn("Tile map file not found.");
        return spiral::Map(0, 0);
    }

    std::fseek(file, 0, SEEK_END);
    long long size = std::ftell(file);
    std::rewind(file);

    if (size <= 0) {
        std::fclose(file);
        spiral::PrintWarn("Tile map file not loaded.");
        return spiral::Map(0, 0);
    }

    uint8_t* bytes = new uint8_t[size];
    std::fread(bytes, 1, size, file);

    std::fclose(file);

    return spiral::GenerateMap(bytes);

}

void spiral::CreateScene (spiral::Scene* &scene, int width, int height, spiral::Map* map, void (*init)(spiral::Window*)) {
    scene = new Scene(width, height, map, init);
}

void spiral::DestroyScene (spiral::Scene* &scene) {
    delete scene;
    scene = nullptr;
}

void spiral::SetScene (spiral::Scene* &scene, spiral::Window* window) {
    if (window->scene) {
        DestroyScene(window->scene.value());
    }
    window->scene = scene;
    for (int i = 0; i < window->players.size(); i++) {
        scene->sprites.push_back(window->players[i]);
    }
    scene->scene_init(window);
}

void spiral::DestroySprite (spiral::Sprite* &sprite) {
    delete sprite;
    sprite = nullptr;
}

void spiral::AddSprite (spiral::Sprite* sprite, spiral::Scene* scene) {
    scene->sprites.push_back(sprite);
}

void spiral::AddPlayer (spiral::Sprite* sprite, spiral::Window* window) {
    window->players.push_back(sprite);
    if (window->scene) {
        (*window->scene)->sprites.push_back(sprite);
    }
}