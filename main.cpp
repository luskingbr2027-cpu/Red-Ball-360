#include "../include/game_types.h"
#include <cstdio>

namespace redball360 {
class Game {
public:
    Game();
    void step(const InputState& raw_input, float frame_dt);
    const Player& player() const;
    const Camera& camera() const;
    bool is_paused() const;
};
} // namespace redball360

int main() {
    redball360::Game game;

    redball360::InputState move_right{};
    move_right.move_x = 1.0f;

    for (int i = 0; i < 120; ++i) {
        if (i == 30) {
            move_right.jump_pressed = true;
            move_right.jump_held = true;
        } else {
            move_right.jump_pressed = false;
        }
        game.step(move_right, redball360::FIXED_DT);
    }

    const auto& p = game.player();
    const auto& c = game.camera();
    std::printf("Red Ball 360 prototype | pos=(%.1f, %.1f) vel=(%.1f, %.1f) cam=(%.1f, %.1f) coins=%d\n",
                p.pos.x, p.pos.y, p.vel.x, p.vel.y, c.pos.x, c.pos.y, p.coins);
    return 0;
}
