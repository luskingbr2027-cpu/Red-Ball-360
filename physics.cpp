#include "../include/game_types.h"
#include <algorithm>
#include <cmath>

namespace redball360 {

namespace {
Vec2 closest_point_on_rect(const Vec2& p, const Rect& r) {
    return Vec2{
        std::clamp(p.x, r.x, r.x + r.w),
        std::clamp(p.y, r.y, r.y + r.h)
    };
}
} // namespace

void update_moving_platforms(LevelData& level, float dt) {
    for (auto& mp : level.moving_platforms) {
        float dx = mp.end_pos.x - mp.start_pos.x;
        float dy = mp.end_pos.y - mp.start_pos.y;
        float dist = std::sqrt(dx * dx + dy * dy);
        float step_t = (dist > 0.001f) ? ((mp.speed * dt) / dist) : 0.0f;

        mp.progress += static_cast<float>(mp.direction) * step_t;
        if (mp.progress >= 1.0f) {
            mp.progress = 1.0f;
            mp.direction = -1;
        } else if (mp.progress <= 0.0f) {
            mp.progress = 0.0f;
            mp.direction = 1;
        }

        float prev_x = mp.rect.x;
        float prev_y = mp.rect.y;
        mp.rect.x = mp.start_pos.x + dx * mp.progress;
        mp.rect.y = mp.start_pos.y + dy * mp.progress;
        mp.delta.x = mp.rect.x - prev_x;
        mp.delta.y = mp.rect.y - prev_y;
    }
}

void update_player_physics(Player& player, const InputState& input,
                           LevelData& level, const PhysicsConfig& cfg, float dt) {
    if (player.dead || player.level_cleared) {
        return;
    }

    update_moving_platforms(level, dt);

    if (player.hurt_timer > 0.0f) {
        player.hurt_timer = std::max(0.0f, player.hurt_timer - dt);
    }

    if (player.on_ground) {
        player.coyote_timer = cfg.coyote_time;
    } else {
        player.coyote_timer = std::max(0.0f, player.coyote_timer - dt);
    }

    if (input.jump_pressed) {
        player.jump_buffer_timer = cfg.jump_buffer_time;
    } else {
        player.jump_buffer_timer = std::max(0.0f, player.jump_buffer_timer - dt);
    }

    const float target_vx = input.move_x * cfg.max_speed_x;
    const float accel = (std::fabs(target_vx) > 0.01f)
        ? (player.on_ground ? cfg.accel_ground : cfg.accel_air)
        : (player.on_ground ? cfg.decel_ground : cfg.decel_air);

    if (player.vel.x < target_vx) {
        player.vel.x = std::min(target_vx, player.vel.x + accel * dt);
    } else if (player.vel.x > target_vx) {
        player.vel.x = std::max(target_vx, player.vel.x - accel * dt);
    }

    if (player.jump_buffer_timer > 0.0f && player.coyote_timer > 0.0f) {
        player.vel.y = cfg.jump_velocity;
        player.on_ground = false;
        player.coyote_timer = 0.0f;
        player.jump_buffer_timer = 0.0f;
    }

    const float grav_scale = (player.vel.y > 0.0f) ? cfg.fall_gravity_multiplier : 1.0f;
    player.vel.y = std::min(cfg.max_fall_speed, player.vel.y + cfg.gravity * grav_scale * dt);

    const float prev_x = player.pos.x;
    player.pos.x += player.vel.x * dt;
    player.pos.y += player.vel.y * dt;

    player.pos.x = std::clamp(player.pos.x, player.radius, level.level_width - player.radius);
    player.rotation += (player.pos.x - prev_x) / std::max(1.0f, player.radius);

    player.on_ground = false;
    for (const auto& plat : level.platforms) {
        Vec2 closest = closest_point_on_rect(player.pos, plat);
        float dx = player.pos.x - closest.x;
        float dy = player.pos.y - closest.y;
        float dist_sq = dx * dx + dy * dy;

        if (dist_sq < player.radius * player.radius) {
            float dist = std::sqrt(dist_sq);
            Vec2 normal{0.0f, -1.0f};
            float penetration = player.radius - dist;

            if (dist > 0.0001f) {
                normal.x = dx / dist;
                normal.y = dy / dist;
            } else {
                float left_pen = std::fabs(player.pos.x - plat.x);
                float right_pen = std::fabs((plat.x + plat.w) - player.pos.x);
                float top_pen = std::fabs(player.pos.y - plat.y);
                float bot_pen = std::fabs((plat.y + plat.h) - player.pos.y);
                float min_pen = std::min({left_pen, right_pen, top_pen, bot_pen});

                if (min_pen == top_pen) { normal = {0.0f, -1.0f}; penetration = top_pen + player.radius; }
                else if (min_pen == bot_pen) { normal = {0.0f, 1.0f}; penetration = bot_pen + player.radius; }
                else if (min_pen == left_pen) { normal = {-1.0f, 0.0f}; penetration = left_pen + player.radius; }
                else { normal = {1.0f, 0.0f}; penetration = right_pen + player.radius; }
            }

            player.pos.x += normal.x * penetration;
            player.pos.y += normal.y * penetration;

            float vn = player.vel.x * normal.x + player.vel.y * normal.y;
            if (vn < 0.0f) {
                player.vel.x -= vn * normal.x;
                player.vel.y -= vn * normal.y;
            }

            if (normal.y < -0.7f) {
                player.on_ground = true;
            }
        }
    }

    for (const auto& mp : level.moving_platforms) {
        Vec2 closest = closest_point_on_rect(player.pos, mp.rect);
        float dx = player.pos.x - closest.x;
        float dy = player.pos.y - closest.y;
        float dist_sq = dx * dx + dy * dy;

        if (dist_sq < player.radius * player.radius) {
            float dist = std::sqrt(dist_sq);
            Vec2 normal{0.0f, -1.0f};
            float penetration = player.radius - dist;
            if (dist > 0.0001f) {
                normal.x = dx / dist;
                normal.y = dy / dist;
            }
            player.pos.x += normal.x * penetration;
            player.pos.y += normal.y * penetration;

            float vn = player.vel.x * normal.x + player.vel.y * normal.y;
            if (vn < 0.0f) {
                player.vel.x -= vn * normal.x;
                player.vel.y -= vn * normal.y;
            }

            if (normal.y < -0.65f) {
                player.on_ground = true;
                player.pos.x += mp.delta.x;
                player.pos.y += mp.delta.y;
            }
        }
    }

    for (auto& box : level.boxes) {
        Vec2 closest = closest_point_on_rect(player.pos, box.rect);
        float dx = player.pos.x - closest.x;
        float dy = player.pos.y - closest.y;
        float dist_sq = dx * dx + dy * dy;

        if (dist_sq < player.radius * player.radius) {
            float dist = std::sqrt(dist_sq);
            float overlap = player.radius - (dist > 0.0001f ? dist : 0.0f);
            float push_dir = (player.pos.x < box.rect.x + box.rect.w * 0.5f) ? 1.0f : -1.0f;

            if (std::fabs(dx) > std::fabs(dy) && std::fabs(player.vel.x) > 10.0f) {
                float delta_x = push_dir * overlap * 0.8f;
                box.rect.x = std::clamp(box.rect.x + delta_x, 0.0f, level.level_width - box.rect.w);
                player.pos.x -= push_dir * overlap * 0.2f;
            } else if (dy < 0.0f && player.vel.y >= 0.0f) {
                player.pos.y = box.rect.y - player.radius;
                player.vel.y = 0.0f;
                player.on_ground = true;
            }
        }
    }

    for (auto& coin : level.collectibles) {
        if (coin.collected) continue;
        float dx = player.pos.x - coin.pos.x;
        float dy = player.pos.y - coin.pos.y;
        float sum_r = player.radius + coin.radius;
        if (dx * dx + dy * dy <= sum_r * sum_r) {
            coin.collected = true;
            player.coins += 1;
        }
    }

    if (!level.checkpoint_active) {
        float dx = player.pos.x - level.checkpoint_pos.x;
        float dy = player.pos.y - level.checkpoint_pos.y;
        if (dx * dx + dy * dy <= 64.0f * 64.0f) {
            level.checkpoint_active = true;
        }
    }

    Rect player_box{
        player.pos.x - player.radius,
        player.pos.y - player.radius,
        player.radius * 2.0f,
        player.radius * 2.0f
    };
    bool overlaps_goal =
        player_box.x < level.goal_zone.x + level.goal_zone.w &&
        player_box.x + player_box.w > level.goal_zone.x &&
        player_box.y < level.goal_zone.y + level.goal_zone.h &&
        player_box.y + player_box.h > level.goal_zone.y;

    if (overlaps_goal && !level.has_boss) {
        player.level_cleared = true;
        player.anim_state = PlayerAnimState::Victory;
        return;
    }

    if (player.pos.y - player.radius > level.kill_y) {
        player.dead = true;
        player.anim_state = PlayerAnimState::Defeat;
        return;
    }

    if (player.hurt_timer > 0.0f) {
        player.anim_state = PlayerAnimState::Hurt;
    } else if (!player.on_ground) {
        player.anim_state = (player.vel.y < 0.0f) ? PlayerAnimState::Jumping : PlayerAnimState::Falling;
    } else if (std::fabs(player.vel.x) > 18.0f) {
        player.anim_state = PlayerAnimState::Rolling;
    } else {
        player.anim_state = PlayerAnimState::Idle;
    }
}

} // namespace redball360
