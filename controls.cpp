#include "../include/game_types.h"
#include <algorithm>
#include <cmath>

#ifdef RED_BALL_USE_XSDK
// Integração futura com o SDK xsdk do Xbox 360:
// #include <xsdk/input.h>
#endif

namespace redball360 {

namespace {
float apply_deadzone(float raw, float deadzone = 0.18f) {
    float mag = std::fabs(raw);
    if (mag <= deadzone) {
        return 0.0f;
    }
    float sign = (raw >= 0.0f) ? 1.0f : -1.0f;
    float norm = (mag - deadzone) / (1.0f - deadzone);
    return sign * std::clamp(norm, 0.0f, 1.0f);
}
} // namespace

InputState poll_xbox360_controls(const InputState& previous) {
    InputState state{};

#ifdef RED_BALL_USE_XSDK
    // Quando compilado com xsdk para Xbox 360:
    // Ler analógico esquerdo (LX), botão A (pular), Start (pausar),
    // B (voltar nos menus) e RB (reiniciar fase) diretamente do controle.
    (void)previous;
#else
    state.move_x = apply_deadzone(previous.move_x);
    state.move_y = apply_deadzone(previous.move_y);
    state.jump_held = previous.jump_held;
    state.jump_pressed = previous.jump_held && !previous.jump_pressed;
    state.pause_pressed = previous.pause_pressed;
    state.back_pressed = previous.back_pressed;
    state.restart_pressed = previous.restart_pressed;
#endif

    return state;
}

} // namespace redball360
