#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum { COUNT_ONE = 1, COUNT_FOUR = 4, COUNT_SEVEN = 7 } SymbolCount;

typedef struct {
  float symbol_scale;
  float timeout_s;
  SymbolCount symbol_count;
  bool add_heart;  // add heart at first level
} LevelInfo;

typedef struct {
  uint32_t level_count;
  LevelInfo level;
} LevelSet;

typedef struct {
  uint32_t total_level;        // 0 - based
  uint32_t current_set_level;  // 0 - based
  LevelSet const *current_set;
} LevelIterator;

bool iter_levels(LevelInfo level_info[1], LevelIterator iter[1]);

extern const LevelSet g_levels_easy[];
