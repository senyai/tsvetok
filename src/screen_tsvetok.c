#include <cui/cui.h>
#include <cui/cui_app.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "flower.h"
#include "levels.h"
#include "utils.h"

GameResult g_game_result;
extern Game *g_cur_game;
extern cui_vec2 g_petals[6][6];

static void draw_heart(cui_ctx *ui, cui_vec2 center, float scale,
                       cui_color color) {
  int const HEART_POINTS = 32;
  cui_vec2 pts[HEART_POINTS];
  for (int i = 0; i < HEART_POINTS; i++) {
    float t = (float)i / HEART_POINTS * 2.0f * 3.14159265f;
    float x = 16.0f * powf(sinf(t), 3.0f);
    float y = 13.0f * cosf(t) - 5.0f * cosf(2.0f * t) - 2.0f * cosf(3.0f * t) -
              cosf(4.0f * t);
    pts[i] = (cui_vec2){
        center.x + x * scale,
        center.y - y * scale  // Screen Y axis is downward, so negate
    };
  }
  cui_draw_polygon(ui, pts, HEART_POINTS, color);
  cui_draw_polyline(ui, pts, HEART_POINTS, 3, CUI_COLOR_FOREGROUND, true);
}

static void paint_hearts(cui_ctx *ui, cui_rect r, void *user) {
  int hears = *((int *)user);
  float h = r.h;
  cui_color const color = CUI_RGB(0xdd0000);

  for (int i = 0; i < hears; ++i) {
    draw_heart(ui, (cui_vec2){.x = r.x + h * 0.5 + i * (h + 10), .y = h * 0.7},
               1.3, color);
  }
}

static void paint_timer(cui_ctx *ui, cui_rect r, void *user) {
  float remaining_ratio = *((float *)user);
  if (remaining_ratio < 0.0f) remaining_ratio = 0.0f;
  if (remaining_ratio > 1.0f) remaining_ratio = 1.0f;
  r.h -= 200.0f;
  r.y += 100.0f;
  cui_draw_rect(ui, r, CUI_CORNERS(4), CUI_COLOR_BORDER_STRONG);

  float const fg_height = r.h * remaining_ratio;
  cui_rect fg = {
      .x = r.x, .y = r.y + (r.h - fg_height), .w = r.w, .h = fg_height};
  cui_draw_rect(ui, fg, CUI_CORNERS(4), CUI_COLOR_ACCENT);
}

void *screen_tsvetok(cui_app *app) {
  LevelIterator level_iter = {.total_level = 0};
  LevelInfo const *level_info = iter_levels(g_cur_game, &level_iter);
  if (!level_info) {
    goto next_screen;  // why would anyone pass us 0 levels?
  }

  flower_state state = create_flower_state(level_info);
  int hearts = 3;
  float seconds_passed = 0.0f;
  float seconds_total = level_info->timeout_s;
  static char level_str[16] = {'1'};

  while (cui_app_frame(app)) {
    cui_ctx *ui = cui_app_ui(app);
    seconds_passed += cui_delta_time(ui);
    cui_request_wakeup(ui, 0.05f);
    if (seconds_passed >= seconds_total) {
      seconds_passed = 0;
      if (--hearts == 0) {
        goto next_screen;
      }
    }
    float const time = seconds_passed / seconds_total;
    cui_column(ui, .gap = -60, .width = CUI_FILL, .height = CUI_FILL,
               .bg = CUI_COLOR_SUCCESS) {
      cui_row(ui, .pad = 10, .width = CUI_FILL, .justify = CUI_JUSTIFY_END) {
        cui_canvas(ui, "hearts", CUI_FILL, CUI_FILL, paint_hearts, &hearts,
                   sizeof(hearts));
        cui_text(ui, level_str, .font = CUI_FONT_MEDIUM, .size = 31,
                 .color = CUI_COLOR_ACCENT);
      }

      cui_canvas_result cr;
      cui_row(ui, .gap = -10, .width = CUI_FILL, .height = CUI_FILL) {
        cui_canvas(ui, "timer", CUI_PX(30), CUI_FILL, paint_timer, &time,
                   sizeof(time));

        cr = cui_canvas(ui, "flower", CUI_FILL, CUI_FILL, paint_flower, &state,
                        sizeof(state));
      }
      cui_row(ui, .pad = 10, .width = CUI_FILL, .justify = CUI_JUSTIFY_END) {
        if (cui_button(ui, "Give up", .size = CUI_SIZE_SM)) {
          goto next_screen;
        }
      }

      if (cr.hovered) {
        float mx = cr.mouse.x + cr.rect.x;
        float my = cr.mouse.y + cr.rect.y;
        flower_size const flower = get_flower_size(&cr.rect);
        int hit = -1;

        for (int i = 0; i < 6; i++) {
          cui_vec2 pts[6];
          flower_scale(pts, g_petals[i], &flower);
          if (point_in_hexagon(pts, mx, my)) {
            hit = i;
            break;
          }
        }
        state.clicked_index = hit;
      }
      if (cui_key_pressed(ui, CUI_KEY_Q)) {
        cr.clicked = true;
        state.clicked_index = 3;
      }
      if (cui_key_pressed(ui, CUI_KEY_W)) {
        cr.clicked = true;
        state.clicked_index = 4;
      }
      if (cui_key_pressed(ui, CUI_KEY_E)) {
        cr.clicked = true;
        state.clicked_index = 5;
      }
      if (cui_key_pressed(ui, CUI_KEY_A)) {
        cr.clicked = true;
        state.clicked_index = 2;
      }
      if (cui_key_pressed(ui, CUI_KEY_S)) {
        cr.clicked = true;
        state.clicked_index = 1;
      }
      if (cui_key_pressed(ui, CUI_KEY_D)) {
        cr.clicked = true;
        state.clicked_index = 0;
      }
      if (cui_key_pressed(ui, CUI_KEY_F11)) {
        if (cui_app_window_state(NULL) == CUI_WINDOW_FULLSCREEN)
          cui_app_restore(NULL);
        else
          cui_app_fullscreen(NULL);
      }

      if (cr.clicked) {
        if (state.clicked_index == state.current_petal) {
          level_info = iter_levels(g_cur_game, &level_iter);
          if (!level_info) {
            goto next_screen;
          }
          seconds_total = level_info->timeout_s;
          if (level_info->add_heart && level_iter.current_set_level == 0) {
            hearts = hearts >= 3 ? hearts : hearts + 1;
          }
          state = create_flower_state(level_info);
          seconds_passed = 0.0f;
          snprintf(level_str, sizeof level_str, "%d", level_iter.total_level);
        } else if (state.clicked_index != -1) {
          if (--hearts == 0) {
            goto next_screen;
          }

          seconds_passed = 0.0f;
          state.clicked_color = CUI_COLOR_DANGER;
        }
      }
    }
  }
  return NULL;
next_screen:
  g_game_result.level = level_iter.total_level;
  return (void *)screen_end;
}