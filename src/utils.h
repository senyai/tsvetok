#pragma once
#include <stdint.h>

// screens
struct cui_app;
typedef void* (*screen_function_t)(struct cui_app* app);
void* screen_start(struct cui_app* app);
void* screen_tsvetok(struct cui_app* app);
void* screen_end(struct cui_app* app);

typedef struct {
  int level;
} GameResult;
extern GameResult g_game_result;

// random
typedef struct ranctx {
  uint32_t a, b, c, d;
} ranctx;

uint32_t ranval(ranctx x[1]);
ranctx raninit(double seed);
uint32_t random_uint32(ranctx x[1], uint32_t min, uint32_t max);
