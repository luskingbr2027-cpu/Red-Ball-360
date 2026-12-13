#include "../include/game_types.h"

namespace redball360 {

LevelData create_world1_level1();
InputState poll_xbox360_controls(const InputState& previous);
void update_player_physics(Player& player, const InputState& input,
                           LevelData& level, const PhysicsConfig& cfg, float dt);
void update_camera(Camera& cam, const Player& player, const LevelData& level, float dt);

class Game {
public:
    Game() { reset_level(false); }

    void reset_level(bool to_checkpoint) {
        level_ = create_world1_level1();
        player_ = Player{};
        player_.coins = 0;

        if (to_checkpoint && level_.checkpoint_active) {
            player_.pos = level_.checkpoint_pos;
        } else {
            level_.checkpoint_active = false;
            player_.pos = level_.spawn_pos;
        }
        cam_.pos = {0.0f, 0.0f};
    }

    void step(const InputState& raw_input, float frame_dt) {
        accumulator_ += frame_dt;
        prev_input_ = poll_xbox360_controls(raw_input);

        if (prev_input_.restart_pressed) {
            reset_level(false);
            accumulator_ = 0.0f;
            return;
        }

        if (prev_input_.pause_pressed) {
            paused_ = !paused_;
        }

        if (paused_) {
            return;
        }

        while (accumulator_ >= FIXED_DT) {
            if (player_.dead) {
                reset_level(level_.checkpoint_active);
            } else {
                update_player_physics(player_, prev_input_, level_, physics_cfg_, FIXED_DT);
                update_camera(cam_, player_, level_, FIXED_DT);
            }
            accumulator_ -= FIXED_DT;
        }
    }

    const Player& player() const { return player_; }
    const Camera& camera() const { return cam_; }
    const LevelData& level() const { return level_; }
    bool is_paused() const { return paused_; }

private:
    PhysicsConfig physics_cfg_{};
    LevelData level_{};
    Player player_{};
    Camera cam_{};
    InputState prev_input_{};
    float accumulator_ = 0.0f;
    bool paused_ = false;
};

} // namespace redball360
