#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace redball360 {

constexpr int VIRTUAL_WIDTH  = 1280;
constexpr int VIRTUAL_HEIGHT = 720;
constexpr float FIXED_DT     = 1.0f / 60.0f;

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct Rect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

enum class PlayerAnimState {
    Idle,
    Rolling,
    Jumping,
    Falling,
    Hurt,
    Victory,
    Defeat
};

enum class EnemyBehavior {
    Patrol,
    PlatformMover,
    Chaser,
    WorldHazard
};

enum class ScreenState {
    MainMenu,
    WorldSelect,
    LevelSelect,
    Playing,
    Paused,
    Settings,
    Credits,
    Victory,
    Defeat
};

struct InputState {
    float move_x = 0.0f;          // Analógico esquerdo (-1.0 a 1.0)
    float move_y = 0.0f;
    bool jump_pressed = false;      // Botão A (borda de pressionar)
    bool jump_held = false;
    bool pause_pressed = false;     // Start
    bool back_pressed = false;      // B
    bool restart_pressed = false;   // RB
};

struct MovingPlatform {
    Rect rect;
    Vec2 start_pos;
    Vec2 end_pos;
    float speed = 90.0f;
    float progress = 0.0f;
    int direction = 1;
    Vec2 delta{0.0f, 0.0f};
};

struct PushBox {
    Rect rect;
    Vec2 vel;
    float mass = 1.5f;
    bool on_ground = false;
};

struct Collectible {
    Vec2 pos;
    float radius = 12.0f;
    bool collected = false;
};

struct Enemy {
    int id = 0;
    EnemyBehavior behavior = EnemyBehavior::Patrol;
    Vec2 pos{0.0f, 0.0f};
    Vec2 vel{0.0f, 0.0f};
    float radius = 20.0f;
    float min_x = 0.0f;
    float max_x = 0.0f;
    float patrol_speed = 110.0f;
    float chase_range = 280.0f;
    float chase_speed = 165.0f;
    int hp = 1;
    bool alive = true;
    int dir = 1;
};

struct Boss {
    std::string name;
    int world_index = 1;
    Vec2 pos{0.0f, 0.0f};
    Vec2 vel{0.0f, 0.0f};
    float radius = 46.0f;
    int hp = 10;
    int max_hp = 10;
    float pattern_timer = 0.0f;
    float vulnerable_timer = 0.0f;
    bool vulnerable = false;
    bool defeated = false;
    int phase = 1;
    int dir = -1;
};

struct LevelData {
    std::string name;
    int world_index = 1;
    int level_index = 1;
    float level_width = 3200.0f;
    float level_height = 720.0f;
    float kill_y = 780.0f;

    Vec2 spawn_pos{140.0f, 420.0f};
    Vec2 checkpoint_pos{1550.0f, 420.0f};
    bool checkpoint_active = false;
    Rect goal_zone{2960.0f, 380.0f, 90.0f, 140.0f};
    bool has_boss = false;

    std::vector<Rect> platforms;
    std::vector<MovingPlatform> moving_platforms;
    std::vector<PushBox> boxes;
    std::vector<Collectible> collectibles;
    std::vector<Enemy> enemies;
    Boss boss{};
};

struct PhysicsConfig {
    float gravity = 1650.0f;
    float fall_gravity_multiplier = 1.25f;
    float jump_velocity = -670.0f;
    float accel_ground = 2400.0f;
    float decel_ground = 2600.0f;
    float accel_air = 1400.0f;
    float decel_air = 700.0f;
    float max_speed_x = 430.0f;
    float max_fall_speed = 980.0f;
    float coyote_time = 0.09f;
    float jump_buffer_time = 0.10f;
    int max_hp = 3;
    float invuln_time = 1.0f;
};

struct Player {
    Vec2 pos{140.0f, 420.0f};
    Vec2 vel{0.0f, 0.0f};
    float radius = 24.0f;
    float rotation = 0.0f;

    int hp = 3;
    int max_hp = 3;
    bool on_ground = false;
    bool dead = false;
    bool level_cleared = false;

    float coyote_timer = 0.0f;
    float jump_buffer_timer = 0.0f;
    float hurt_timer = 0.0f;

    int coins = 0;
    PlayerAnimState anim_state = PlayerAnimState::Idle;
};

struct Camera {
    Vec2 pos{0.0f, 0.0f};
    float smooth_speed = 8.5f;
    float look_ahead_x = 90.0f;
};

struct LevelProgress {
    bool unlocked = false;
    bool completed = false;
    int stars = 0;
    int best_coins = 0;
};

struct SaveData {
    int selected_world = 1;
    int selected_level = 1;
    int total_coins = 0;
    float music_volume = 0.8f;
    float sfx_volume = 0.9f;
    LevelProgress levels[3][10]{};
};

} // namespace redball360
