#include "../include/game_types.h"
#include <algorithm>
#include <cmath>

namespace redball360 {

void update_camera(Camera& cam, const Player& player, const LevelData& level, float dt) {
    float dir_bias = 0.0f;
    if (player.vel.x > 25.0f) dir_bias = cam.look_ahead_x;
    else if (player.vel.x < -25.0f) dir_bias = -cam.look_ahead_x;

    float target_x = player.pos.x + dir_bias - (VIRTUAL_WIDTH * 0.42f);
    float target_y = player.pos.y - (VIRTUAL_HEIGHT * 0.55f);

    float max_cam_x = std::max(0.0f, level.level_width - VIRTUAL_WIDTH);
    float max_cam_y = std::max(0.0f, level.level_height - VIRTUAL_HEIGHT);

    target_x = std::clamp(target_x, 0.0f, max_cam_x);
    target_y = std::clamp(target_y, 0.0f, max_cam_y);

    float blend = 1.0f - std::exp(-cam.smooth_speed * dt);
    cam.pos.x += (target_x - cam.pos.x) * blend;
    cam.pos.y += (target_y - cam.pos.y) * blend;
}

} // namespace redball360
