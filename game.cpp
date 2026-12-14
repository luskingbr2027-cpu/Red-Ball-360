#include "../include/game_types.h"
#include "audio.cpp"
#include "menu.cpp"

namespace redball360 {

LevelData create_level(int world_index, int level_index);
InputState poll_xbox360_controls(const InputState& previous);
void update_player_physics(Player& player, const InputState& input,
                           LevelData& level, const PhysicsConfig& cfg, float dt);
void update_enemies(Player& player, LevelData& level, const PhysicsConfig& cfg, float dt);
void update_boss(Player& player, LevelData& level, const PhysicsConfig& cfg, float dt);
void update_camera(Camera& cam, const Player& player, const LevelData& level, float dt);
SaveData create_default_save();
bool save_progress_file(const SaveData& data, const char* path);
bool load_progress_file(SaveData& out_data, const char* path);
void record_level_completion(SaveData& data, int world_index, int level_index,
                             int coins_collected, int total_coins_in_level);

class Game {
public:
    Game() {
        load_progress_file(save_, save_path_);
        audio_.set_volumes(save_.music_volume, save_.sfx_volume);
        load_level(save_.selected_world, save_.selected_level, false);
        menu_.screen = ScreenState::Playing;
        audio_.play_music("campo_verde");
    }

    void load_level(int world_idx, int level_idx, bool to_checkpoint) {
        level_ = create_level(world_idx, level_idx);
        player_ = Player{};
        player_.max_hp = physics_cfg_.max_hp;
        player_.hp = physics_cfg_.max_hp;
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

        if (prev_input_.restart_pressed && menu_.screen == ScreenState::Playing) {
            load_level(level_.world_index, level_.level_index, false);
            accumulator_ = 0.0f;
            return;
        }

        if (prev_input_.pause_pressed) {
            if (menu_.screen == ScreenState::Playing) {
                menu_.screen = ScreenState::Paused;
                menu_.cursor_index = 0;
            } else if (menu_.screen == ScreenState::Paused) {
                menu_.screen = ScreenState::Playing;
            }
        }

        if (menu_.screen != ScreenState::Playing) {
            int next_w = level_.world_index;
            int next_l = level_.level_index;
            bool start_requested = false;
            menu_.handle_input(prev_input_, save_, next_w, next_l, start_requested);
            audio_.set_volumes(save_.music_volume, save_.sfx_volume);
            if (start_requested) {
                load_level(next_w, next_l, false);
                accumulator_ = 0.0f;
            }
            return;
        }

        while (accumulator_ >= FIXED_DT) {
            int prev_coins = player_.coins;
            int prev_hp = player_.hp;
            bool prev_cp = level_.checkpoint_active;

            if (player_.dead) {
                audio_.play_sfx(SoundEffect::Defeat);
                menu_.screen = ScreenState::Defeat;
                menu_.cursor_index = 0;
                break;
            }

            update_player_physics(player_, prev_input_, level_, physics_cfg_, FIXED_DT);
            update_enemies(player_, level_, physics_cfg_, FIXED_DT);
            update_boss(player_, level_, physics_cfg_, FIXED_DT);
            update_camera(cam_, player_, level_, FIXED_DT);

            if (player_.coins > prev_coins) audio_.play_sfx(SoundEffect::Coin);
            if (player_.hp < prev_hp) audio_.play_sfx(SoundEffect::Hit);
            if (!prev_cp && level_.checkpoint_active) audio_.play_sfx(SoundEffect::Checkpoint);

            if (player_.level_cleared) {
                audio_.play_sfx(SoundEffect::Victory);
                record_level_completion(save_, level_.world_index, level_.level_index,
                                        player_.coins, static_cast<int>(level_.collectibles.size()));
                save_progress_file(save_, save_path_);
                menu_.screen = ScreenState::Victory;
                menu_.cursor_index = 0;
                break;
            }

            accumulator_ -= FIXED_DT;
        }
    }

    const Player& player() const { return player_; }
    const Camera& camera() const { return cam_; }
    const LevelData& level() const { return level_; }
    const SaveData& save() const { return save_; }
    ScreenState screen_state() const { return menu_.screen; }

private:
    const char* save_path_ = "redball360_save.bin";
    PhysicsConfig physics_cfg_{};
    LevelData level_{};
    Player player_{};
    Camera cam_{};
    SaveData save_{};
    MenuSystem menu_{};
    AudioSystem audio_{};
    InputState prev_input_{};
    float accumulator_ = 0.0f;
};

} // namespace redball360
