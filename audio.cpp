#include "../include/game_types.h"
#include <algorithm>
#include <cstdio>

namespace redball360 {

enum class SoundEffect {
    Jump,
    Coin,
    Hit,
    Stomp,
    Checkpoint,
    Victory,
    Defeat
};

class AudioSystem {
public:
    void set_volumes(float music_vol, float sfx_vol) {
        music_volume_ = std::clamp(music_vol, 0.0f, 1.0f);
        sfx_volume_ = std::clamp(sfx_vol, 0.0f, 1.0f);
    }

    void play_music(const char* track_id) {
        active_music_ = track_id ? track_id : "";
        if (music_volume_ > 0.0f) {
            std::printf("[Audio] Musica: %s (vol=%.2f)\n", active_music_.c_str(), music_volume_);
        }
    }

    void play_sfx(SoundEffect sfx) {
        if (sfx_volume_ <= 0.0f) {
            return;
        }
        const char* name = "sfx";
        switch (sfx) {
            case SoundEffect::Jump: name = "pulo"; break;
            case SoundEffect::Coin: name = "coleta"; break;
            case SoundEffect::Hit: name = "dano"; break;
            case SoundEffect::Stomp: name = "derrota_inimigo"; break;
            case SoundEffect::Checkpoint: name = "checkpoint"; break;
            case SoundEffect::Victory: name = "vitoria"; break;
            case SoundEffect::Defeat: name = "derrota"; break;
        }
        std::printf("[Audio] SFX: %s (vol=%.2f)\n", name, sfx_volume_);
    }

private:
    float music_volume_ = 0.8f;
    float sfx_volume_ = 0.9f;
    std::string active_music_;
};

} // namespace redball360
