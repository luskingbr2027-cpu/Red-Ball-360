#include "../include/game_types.h"
#include <algorithm>
#include <cstdio>

namespace redball360 {

class MenuSystem {
public:
    ScreenState screen = ScreenState::MainMenu;
    int cursor_index = 0;

    void handle_input(const InputState& input, SaveData& save,
                      int& out_world, int& out_level, bool& start_game_requested) {
        start_game_requested = false;

        int max_items = 4;
        switch (screen) {
            case ScreenState::MainMenu:   max_items = 5; break; // Continuar, Jogar, Configuracoes, Creditos, Sair
            case ScreenState::WorldSelect:max_items = 3; break; // Mundo 1, 2, 3
            case ScreenState::LevelSelect:max_items = 10; break;// Fases 1..10
            case ScreenState::Paused:     max_items = 4; break; // Continuar, Reiniciar, Configuracoes, Menu Principal
            case ScreenState::Settings:   max_items = 3; break; // Musica, SFX, Controles
            case ScreenState::Credits:    max_items = 1; break;
            case ScreenState::Victory:    max_items = 2; break; // Proxima Fase, Menu Principal
            case ScreenState::Defeat:     max_items = 2; break; // Tentar Novamente, Menu Principal
            case ScreenState::Playing:    return;
        }

        if (input.move_y > 0.4f) {
            cursor_index = (cursor_index + 1) % max_items;
        } else if (input.move_y < -0.4f) {
            cursor_index = (cursor_index - 1 + max_items) % max_items;
        }

        if (input.back_pressed) {
            if (screen == ScreenState::LevelSelect) screen = ScreenState::WorldSelect;
            else if (screen == ScreenState::WorldSelect || screen == ScreenState::Settings || screen == ScreenState::Credits)
                screen = ScreenState::MainMenu;
            else if (screen == ScreenState::Paused) screen = ScreenState::Playing;
            cursor_index = 0;
            return;
        }

        if (input.jump_pressed) {
            if (screen == ScreenState::MainMenu) {
                if (cursor_index == 0 || cursor_index == 1) {
                    screen = ScreenState::WorldSelect;
                    cursor_index = 0;
                } else if (cursor_index == 2) {
                    screen = ScreenState::Settings;
                    cursor_index = 0;
                } else if (cursor_index == 3) {
                    screen = ScreenState::Credits;
                    cursor_index = 0;
                }
            } else if (screen == ScreenState::WorldSelect) {
                save.selected_world = cursor_index + 1;
                screen = ScreenState::LevelSelect;
                cursor_index = 0;
            } else if (screen == ScreenState::LevelSelect) {
                int w = save.selected_world - 1;
                int l = cursor_index;
                if (save.levels[w][l].unlocked) {
                    save.selected_level = cursor_index + 1;
                    out_world = save.selected_world;
                    out_level = save.selected_level;
                    screen = ScreenState::Playing;
                    start_game_requested = true;
                }
            } else if (screen == ScreenState::Settings) {
                if (cursor_index == 0) {
                    save.music_volume = (save.music_volume >= 1.0f) ? 0.0f : std::min(1.0f, save.music_volume + 0.2f);
                } else if (cursor_index == 1) {
                    save.sfx_volume = (save.sfx_volume >= 1.0f) ? 0.0f : std::min(1.0f, save.sfx_volume + 0.2f);
                } else if (cursor_index == 2) {
                    std::printf("[Controles] LX: Mover | A: Pular | Start: Pausar | B: Voltar | RB: Reiniciar\n");
                }
            } else if (screen == ScreenState::Paused) {
                if (cursor_index == 0) {
                    screen = ScreenState::Playing;
                } else if (cursor_index == 1) {
                    out_world = save.selected_world;
                    out_level = save.selected_level;
                    screen = ScreenState::Playing;
                    start_game_requested = true;
                } else if (cursor_index == 2) {
                    screen = ScreenState::Settings;
                    cursor_index = 0;
                } else if (cursor_index == 3) {
                    screen = ScreenState::MainMenu;
                    cursor_index = 0;
                }
            } else if (screen == ScreenState::Victory) {
                if (cursor_index == 0) {
                    if (save.selected_level < 10) {
                        save.selected_level += 1;
                    } else if (save.selected_world < 3) {
                        save.selected_world += 1;
                        save.selected_level = 1;
                    }
                    out_world = save.selected_world;
                    out_level = save.selected_level;
                    screen = ScreenState::Playing;
                    start_game_requested = true;
                } else {
                    screen = ScreenState::MainMenu;
                    cursor_index = 0;
                }
            } else if (screen == ScreenState::Defeat) {
                if (cursor_index == 0) {
                    out_world = save.selected_world;
                    out_level = save.selected_level;
                    screen = ScreenState::Playing;
                    start_game_requested = true;
                } else {
                    screen = ScreenState::MainMenu;
                    cursor_index = 0;
                }
            }
        }
    }
};

} // namespace redball360
