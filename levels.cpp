#include "../include/game_types.h"

namespace redball360 {

LevelData create_world1_level1() {
    LevelData lvl{};
    lvl.name = "Campo Verde - Fase 1";
    lvl.world_index = 1;
    lvl.level_index = 1;
    lvl.level_width = 3200.0f;
    lvl.level_height = 720.0f;
    lvl.kill_y = 780.0f;

    lvl.spawn_pos = {140.0f, 480.0f};
    lvl.checkpoint_pos = {1560.0f, 480.0f};
    lvl.checkpoint_active = false;
    lvl.goal_zone = {2980.0f, 360.0f, 90.0f, 180.0f};

    lvl.platforms = {
        {0.0f,    540.0f, 920.0f, 180.0f},
        {1050.0f, 540.0f, 760.0f, 180.0f},
        {1260.0f, 445.0f, 170.0f,  28.0f},
        {1940.0f, 540.0f, 1260.0f, 180.0f},
        {2280.0f, 430.0f, 180.0f,  28.0f},
        {2540.0f, 340.0f, 180.0f,  28.0f}
    };

    lvl.boxes = {
        {Rect{2120.0f, 476.0f, 64.0f, 64.0f}, Vec2{0.0f, 0.0f}, 1.5f, false}
    };

    lvl.collectibles = {
        {{420.0f, 495.0f}, 12.0f, false},
        {{760.0f, 495.0f}, 12.0f, false},
        {{1345.0f, 400.0f}, 12.0f, false},
        {{2370.0f, 385.0f}, 12.0f, false},
        {{2630.0f, 295.0f}, 12.0f, false}
    };

    return lvl;
}

} // namespace redball360
