#include "levels.h"

const LevelSet g_levels_easy[] = {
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
    {.level_count = 0},
};

bool iter_levels(LevelInfo level_info[1], LevelIterator iter[1]) {
  if (iter->current_set->level_count == 0) {
    // end of levels
    return false;
  }
  *level_info = iter->current_set->level;
  if (level_info->add_heart && iter->current_set_level != 0) {
    level_info->add_heart = false;
  }
  iter->total_level += 1;
  iter->current_set_level += 1;
  if (iter->current_set_level == iter->current_set->level_count) {
    iter->current_set += 1;
    iter->current_set_level = 0;
  }
  return true;
}
