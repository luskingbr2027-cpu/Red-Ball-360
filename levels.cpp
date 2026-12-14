#include "../include/game_types.h"
#include <string>

namespace redball360 {

namespace {
const char* world_title(int world) {
    switch (world) {
        case 1: return "Campo Verde";
        case 2: return "Fabrica";
        case 3: return "Montanhas";
        default: return "Mundo";
    }
}
} // namespace

LevelData create_level(int world_index, int level_index) {
    int w = (world_index < 1 || world_index > 3) ? 1 : world_index;
    int l = (level_index < 1 || level_index > 10) ? 1 : level_index;

    LevelData lvl{};
    lvl.world_index = w;
    lvl.level_index = l;
    lvl.name = std::string(world_title(w)) + " - Fase " + std::to_string(l);
    lvl.level_width = 3200.0f + static_cast<float>(l - 1) * 120.0f;
    lvl.level_height = 720.0f;
    lvl.kill_y = 780.0f;

    lvl.spawn_pos = {140.0f, 480.0f};
    lvl.checkpoint_pos = {1560.0f, 480.0f};
    lvl.checkpoint_active = false;
    lvl.goal_zone = {lvl.level_width - 220.0f, 360.0f, 90.0f, 180.0f};
    lvl.has_boss = (l == 10);

    float gap_w = 130.0f + static_cast<float>(w - 1) * 35.0f + static_cast<float>(l) * 6.0f;
    float seg1_w = 920.0f;
    float seg2_start = seg1_w + gap_w;
    float seg2_w = 760.0f;
    float seg3_start = seg2_start + seg2_w + gap_w;
    float seg3_w = lvl.level_width - seg3_start;

    lvl.platforms = {
        {0.0f,       540.0f, seg1_w, 180.0f},
        {seg2_start, 540.0f, seg2_w, 180.0f},
        {seg2_start + 210.0f, 445.0f, 170.0f, 28.0f},
        {seg3_start, 540.0f, seg3_w, 180.0f},
        {seg3_start + 340.0f, 430.0f, 180.0f, 28.0f},
        {seg3_start + 600.0f, 340.0f, 180.0f, 28.0f}
    };

    lvl.moving_platforms = {
        MovingPlatform{
            Rect{seg1_w + 20.0f, 490.0f, 120.0f, 24.0f},
            Vec2{seg1_w + 20.0f, 490.0f},
            Vec2{seg2_start - 130.0f, 490.0f},
            75.0f + static_cast<float>(w) * 15.0f,
            0.0f,
            1,
            Vec2{0.0f, 0.0f}
        }
    };

    lvl.boxes = {
        PushBox{Rect{seg3_start + 180.0f, 476.0f, 64.0f, 64.0f}, Vec2{0.0f, 0.0f}, 1.5f, false}
    };

    lvl.collectibles = {
        {{420.0f, 495.0f}, 12.0f, false},
        {{760.0f, 495.0f}, 12.0f, false},
        {{seg2_start + 295.0f, 400.0f}, 12.0f, false},
        {{seg3_start + 430.0f, 385.0f}, 12.0f, false},
        {{seg3_start + 690.0f, 295.0f}, 12.0f, false}
    };

    EnemyBehavior b2 = (w == 2) ? EnemyBehavior::PlatformMover :
                     (w == 3) ? EnemyBehavior::Chaser : EnemyBehavior::Patrol;

    lvl.enemies = {
        Enemy{1, EnemyBehavior::Patrol, {620.0f, 520.0f}, {0.0f, 0.0f}, 20.0f,
              320.0f, 860.0f, 105.0f + static_cast<float>(l) * 5.0f, 260.0f, 160.0f, 1, true, 1},
        Enemy{2, b2, {seg3_start + 260.0f, 520.0f}, {0.0f, 0.0f}, 20.0f,
              seg3_start + 120.0f, seg3_start + 900.0f, 125.0f + static_cast<float>(w) * 15.0f, 300.0f, 180.0f, 1, true, -1}
    };

    if (lvl.has_boss) {
        lvl.boss = Boss{
            std::string("Guardiao de ") + world_title(w),
            w,
            Vec2{lvl.level_width - 360.0f, 494.0f},
            Vec2{0.0f, 0.0f},
            46.0f,
            8 + w * 2,
            8 + w * 2,
            0.0f,
            0.0f,
            false,
            false,
            1,
            -1
        };
    }

    return lvl;
}

} // namespace redball360
