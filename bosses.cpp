#include "../include/game_types.h"
#include <algorithm>
#include <cmath>

namespace redball360 {

void update_boss(Player& player, LevelData& level, const PhysicsConfig& cfg, float dt) {
    if (!level.has_boss || level.boss.defeated) {
        return;
    }

    Boss& boss = level.boss;
    boss.pattern_timer += dt;

    if (boss.vulnerable) {
        boss.vulnerable_timer -= dt;
        boss.vel.x = 0.0f;
        if (boss.vulnerable_timer <= 0.0f) {
            boss.vulnerable = false;
            boss.pattern_timer = 0.0f;
        }
    } else {
        float speed_scale = (boss.hp <= boss.max_hp / 2) ? 1.35f : 1.0f;
        float base_speed = (120.0f + static_cast<float>(boss.world_index) * 35.0f) * speed_scale;
        boss.vel.x = static_cast<float>(boss.dir) * base_speed;
        boss.pos.x += boss.vel.x * dt;

        float left_bound = level.level_width - 780.0f;
        float right_bound = level.level_width - 120.0f;
        if (boss.pos.x <= left_bound) {
            boss.pos.x = left_bound;
            boss.dir = 1;
        } else if (boss.pos.x >= right_bound) {
            boss.pos.x = right_bound;
            boss.dir = -1;
        }

        // Janela clara de vulnerabilidade a cada 3.2s
        if (boss.pattern_timer >= 3.2f) {
            boss.vulnerable = true;
            boss.vulnerable_timer = 1.6f;
        }
    }

    float dx = player.pos.x - boss.pos.x;
    float dy = player.pos.y - boss.pos.y;
    float dist_sq = dx * dx + dy * dy;
    float hit_r = player.radius + boss.radius;

    if (dist_sq <= hit_r * hit_r) {
        bool stomped_weakpoint = boss.vulnerable && (player.vel.y > 0.0f) &&
                               (player.pos.y < boss.pos.y - boss.radius * 0.15f);
        if (stomped_weakpoint) {
            boss.hp = std::max(0, boss.hp - 1);
            boss.vulnerable = false;
            boss.pattern_timer = 0.0f;
            player.vel.y = cfg.jump_velocity * 0.85f;
            player.on_ground = false;

            if (boss.hp <= 0) {
                boss.defeated = true;
                player.level_cleared = true;
                player.anim_state = PlayerAnimState::Victory;
            }
        } else if (player.hurt_timer <= 0.0f && !player.dead && !player.level_cleared) {
            float knock = (dx >= 0.0f) ? 1.0f : -1.0f;
            player.hp = std::max(0, player.hp - 1);
            player.hurt_timer = cfg.invuln_time;
            player.vel.x = knock * 280.0f;
            player.vel.y = -360.0f;
            player.on_ground = false;
            player.anim_state = PlayerAnimState::Hurt;
            if (player.hp <= 0) {
                player.dead = true;
                player.anim_state = PlayerAnimState::Defeat;
            }
        }
    }
}

} // namespace redball360
