#pragma once
/**
 * Everything that is related to drawing the flower
 */
#include <cui/cui.h>
#include <math.h>

#include "levels.h"

typedef struct {
  SymbolCount symbol_count;  // number of symbols per petal
  float symbol_scale;
  // we need to support Khmer language with 70+ letters.
  char *symbols[6][7];  // up to 7 symbols per petal
  char *current_symbol;
  int current_petal;
  int clicked_index;  // -1 means no hexagon clicked
  cui_color clicked_color;
} flower_state;

typedef struct {
  float center_x, center_y, scale;
} flower_size;

flower_state create_flower_state(LevelInfo const level_info[1]);
void paint_flower(cui_ctx *ui, cui_rect r, void *user);
void paint_petal_preview(cui_ctx *ui, cui_rect r, void *user);
bool point_in_hexagon(cui_vec2 const pts[6], float px, float py);

static inline flower_size get_flower_size(cui_rect r[1]) {
  float const size = fmin(r->w, r->h);
  float const scale = size / 3.0;
  float const center_x = r->x + r->w / 2.0;
  float const center_y = r->y + r->h / 2.0;

  return (flower_size){
      .center_x = center_x, .center_y = center_y, .scale = scale};
}

static inline void flower_scale(cui_vec2 dst[6], cui_vec2 const petals[6],
                                flower_size const flower[1]) {
  for (int i = 0; i < 6; i++) {
    dst[i].x = flower->center_x + petals[i].x * flower->scale;
    dst[i].y = flower->center_y + petals[i].y * flower->scale;
  }
}
