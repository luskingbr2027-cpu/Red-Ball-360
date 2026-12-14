#include "../include/game_types.h"
#include <algorithm>
#include <cstdio>

namespace redball360 {

SaveData create_default_save() {
    SaveData data{};
    data.selected_world = 1;
    data.selected_level = 1;
    data.total_coins = 0;
    data.music_volume = 0.8f;
    data.sfx_volume = 0.9f;

    for (int w = 0; w < 3; ++w) {
        for (int l = 0; l < 10; ++l) {
            data.levels[w][l].unlocked = (w == 0 && l == 0);
            data.levels[w][l].completed = false;
            data.levels[w][l].stars = 0;
            data.levels[w][l].best_coins = 0;
        }
    }
    return data;
}

bool save_progress_file(const SaveData& data, const char* path) {
    std::FILE* fp = std::fopen(path, "wb");
    if (!fp) {
        return false;
    }
    std::size_t written = std::fwrite(&data, sizeof(SaveData), 1, fp);
    std::fclose(fp);
    return written == 1;
}

bool load_progress_file(SaveData& out_data, const char* path) {
    std::FILE* fp = std::fopen(path, "rb");
    if (!fp) {
        out_data = create_default_save();
        return false;
    }
    SaveData temp{};
    std::size_t read_count = std::fread(&temp, sizeof(SaveData), 1, fp);
    std::fclose(fp);
    if (read_count != 1) {
        out_data = create_default_save();
        return false;
    }
    temp.music_volume = std::clamp(temp.music_volume, 0.0f, 1.0f);
    temp.sfx_volume = std::clamp(temp.sfx_volume, 0.0f, 1.0f);
    temp.levels[0][0].unlocked = true;
    out_data = temp;
    return true;
}

void record_level_completion(SaveData& data, int world_index, int level_index,
                             int coins_collected, int total_coins_in_level) {
    int w = std::clamp(world_index, 1, 3) - 1;
    int l = std::clamp(level_index, 1, 10) - 1;

    LevelProgress& lp = data.levels[w][l];
    if (coins_collected > lp.best_coins) {
        int diff = coins_collected - lp.best_coins;
        lp.best_coins = coins_collected;
        data.total_coins += diff;
    }
    lp.completed = true;

    int stars = 1;
    if (total_coins_in_level > 0 && coins_collected >= (total_coins_in_level * 3) / 5) {
        stars = 2;
    }
    if (total_coins_in_level > 0 && coins_collected >= total_coins_in_level) {
        stars = 3;
    }
    lp.stars = std::max(lp.stars, stars);

    if (l + 1 < 10) {
        data.levels[w][l + 1].unlocked = true;
    } else if (w + 1 < 3) {
        data.levels[w + 1][0].unlocked = true;
    }
}

} // namespace redball360
