#include "../include/game_types.h"
#include <algorithm>
#include <cmath>

namespace redball360 {

namespace {
void damage_player(Player& player, const PhysicsConfig& cfg, float knock_dir) {
    if (player.hurt_timer > 0.0f || player.dead || player.level_cleared) {
        return;
    }
    player.hp = std::max(0, player.hp - 1);
    player.hurt_timer = cfg.invuln_time;
    player.vel.x = knock_dir * 260.0f;
    player.vel.y = -360.0f;
    player.on_ground = false;
    player.anim_state = PlayerAnimState::Hurt;

    if (player.hp <= 0) {
        player.dead = true;
        player.anim_state = PlayerAnimState::Defeat;
    }
}
} // namespace

void update_enemies(Player& player, LevelData& level, const PhysicsConfig& cfg, float dt) {
    for (auto& enemy : level.enemies) {
        if (!enemy.alive) {
            continue;
        }

        if (enemy.behavior == EnemyBehavior::Chaser) {
            float dx_player = player.pos.x - enemy.pos.x;
            float dy_player = player.pos.y - enemy.pos.y;
            float dist = std::sqrt(dx_player * dx_player + dy_player * dy_player);

            if (dist <= enemy.chase_range && dist > 1.0f) {
                enemy.dir = (dx_player >= 0.0f) ? 1 : -1;
                enemy.vel.x = static_cast<float>(enemy.dir) * enemy.chase_speed;
            } else {
                enemy.vel.x = static_cast<float>(enemy.dir) * enemy.patrol_speed;
            }
        } else {
            enemy.vel.x = static_cast<float>(enemy.dir) * enemy.patrol_speed;
        }

        enemy.pos.x += enemy.vel.x * dt;

        if (enemy.max_x > enemy.min_x) {
            if (enemy.pos.x <= enemy.min_x) {
                enemy.pos.x = enemy.min_x;
                enemy.dir = 1;
            } else if (enemy.pos.x >= enemy.max_x) {
                enemy.pos.x = enemy.max_x;
                enemy.dir = -1;
            }
        }

        float dx = player.pos.x - enemy.pos.x;
        float dy = player.pos.y - enemy.pos.y;
        float dist_sq = dx * dx + dy * dy;
        float hit_r = player.radius + enemy.radius;

        if (dist_sq <= hit_r * hit_r) {
            // Salto por cima derrota o inimigo quando o jogador está caindo sobre ele
            bool stomped = (player.vel.y > 0.0f) && (player.pos.y < enemy.pos.y - enemy.radius * 0.25f);
            if (stomped) {
                enemy.alive = false;
                enemy.hp = 0;
                player.vel.y = cfg.jump_velocity * 0.78f;
                player.on_ground = false;
            } else {
                float knock = (dx >= 0.0f) ? 1.0f : -1.0f;
                damage_player(player, cfg, knock);
            }
        }
    }
}

} // namespace redball360
