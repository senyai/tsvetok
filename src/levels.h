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
  uint32_t level_count;  // total number of levels
  LevelInfo level;       // what to do
} LevelSet;

typedef struct {
  LevelSet *level_sets;
  char *name;  // easy/hard/custom
  int level_sets_count;
} Game;

typedef struct {
  uint32_t total_level;        // 0 - based
  uint32_t current_set_level;  // 0 - based
  LevelSet const *current_set;
} LevelIterator;

LevelInfo const *iter_levels(Game const game[1], LevelIterator iter[1]);
int game_count_levels(Game const *game);

extern const Game g_game_easy;
extern const Game g_game_normal;
extern const Game g_game_hard;
