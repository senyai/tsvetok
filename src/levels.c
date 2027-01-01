#include "levels.h"

#include <stdio.h>

const LevelSet levels_easy[] = {
    {.level_count = 2,
     .level = {.symbol_count = COUNT_ONE,
               .symbol_scale = 0.25f,
               .timeout_s = 7.0}},
    {.level_count = 2,
     .level = {.symbol_count = COUNT_FOUR,
               .symbol_scale = 0.125f,
               .timeout_s = 10.0}},
    {.level_count = 2,
     .level = {.symbol_count = COUNT_SEVEN,
               .symbol_scale = 0.05f,
               .timeout_s = 20.0}},
};

const LevelSet levels_normal[] = {
    {.level_count = 2,
     .level = {.symbol_count = COUNT_FOUR,
               .symbol_scale = 0.25f,
               .timeout_s = 7.0}},
    {.level_count = 2,
     .level = {.symbol_count = COUNT_FOUR,
               .symbol_scale = 0.125f,
               .timeout_s = 10.0}},
    {.level_count = 2,
     .level = {.symbol_count = COUNT_SEVEN,
               .symbol_scale = 0.05f,
               .timeout_s = 20.0}},
    {.level_count = 2,
     .level = {.symbol_count = COUNT_SEVEN,
               .symbol_scale = 0.05f,
               .timeout_s = 20.0}},
    {.level_count = 2,
     .level = {.symbol_count = COUNT_SEVEN,
               .symbol_scale = 0.05f,
               .timeout_s = 20.0}},
    {.level_count = 2,
     .level = {.symbol_count = COUNT_SEVEN,
               .symbol_scale = 0.05f,
               .timeout_s = 20.0}},
};

const LevelSet levels_hard[] = {
    {.level_count = 20,
     .level = {.symbol_count = COUNT_SEVEN,
               .symbol_scale = 0.25f,
               .timeout_s = 10.0}},
    {.level_count = 20,
     .level = {.symbol_count = COUNT_SEVEN,
               .symbol_scale = 0.125f,
               .timeout_s = 7.0}},
};

const Game g_game_easy = {
    .level_sets = (LevelSet*)levels_easy,
    .name = "Easy",
    .level_sets_count = sizeof(levels_easy) / sizeof(*levels_easy),
};

const Game g_game_normal = {
    .level_sets = (LevelSet*)levels_normal,
    .name = "Normal",
    .level_sets_count = sizeof(levels_normal) / sizeof(*levels_normal),
};

const Game g_game_hard = {
    .level_sets = (LevelSet*)levels_hard,
    .name = "hard",
    .level_sets_count = sizeof(levels_hard) / sizeof(*levels_hard),
};

int game_count_levels(Game const* game) {
  int total = 0;
  for (int set_idx = 0; set_idx != game->level_sets_count; ++set_idx) {
    total += game->level_sets[set_idx].level_count;
  }
  return total;
}

LevelInfo const* iter_levels(Game const game[1], LevelIterator iter[1]) {
  if (!iter->current_set) {
    iter->current_set = game->level_sets;
  }
  int current_set_number = iter->current_set - game->level_sets;

  if (current_set_number >= game->level_sets_count) {
    // end of levels
    return NULL;
  }
  LevelInfo const* ret = &iter->current_set->level;
  iter->total_level += 1;
  iter->current_set_level += 1;
  if (iter->current_set_level == iter->current_set->level_count) {
    iter->current_set += 1;
    iter->current_set_level = 0;
  }
  return ret;
}
