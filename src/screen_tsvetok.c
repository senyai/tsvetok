#include <cui/cui.h>
#include <cui/cui_app.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "levels.h"
#include "utils.h"
GameResult g_game_result;

extern ranctx g_random_state;
extern cui_vec2 g_petals[6][6];

static char *all_symbols[] = {
    CUI_ICON_CHECK,
    CUI_ICON_X,
    CUI_ICON_PLUS,
    CUI_ICON_MINUS,
    CUI_ICON_CHEVRON_DOWN,
    CUI_ICON_CHEVRON_UP,
    CUI_ICON_CHEVRON_LEFT,
    CUI_ICON_CHEVRON_RIGHT,
    CUI_ICON_CHEVRONS_UP_DOWN,
    CUI_ICON_CHEVRONS_LEFT,
    CUI_ICON_CHEVRONS_RIGHT,
    CUI_ICON_SEARCH,
    CUI_ICON_SETTINGS,
    CUI_ICON_USER,
    CUI_ICON_USERS,
    CUI_ICON_HOUSE,
    CUI_ICON_BELL,
    CUI_ICON_MAIL,
    CUI_ICON_CALENDAR,
    CUI_ICON_CLOCK,
    CUI_ICON_TRASH_2,
    CUI_ICON_PENCIL,
    CUI_ICON_COPY,
    CUI_ICON_CHECK_CHECK,
    CUI_ICON_EYE,
    CUI_ICON_EYE_OFF,
    CUI_ICON_LOCK,
    CUI_ICON_UNLOCK,
    CUI_ICON_STAR,
    CUI_ICON_HEART,
    CUI_ICON_INFO,
    CUI_ICON_CIRCLE_ALERT,
    CUI_ICON_TRIANGLE_ALERT,
    CUI_ICON_CIRCLE_CHECK,
    CUI_ICON_CIRCLE_X,
    CUI_ICON_CIRCLE_HELP,
    CUI_ICON_ELLIPSIS,
    CUI_ICON_ELLIPSIS_VERTICAL,
    CUI_ICON_MENU,
    CUI_ICON_PANEL_LEFT,
    CUI_ICON_SUN,
    CUI_ICON_MOON,
    CUI_ICON_MONITOR,
    CUI_ICON_DOWNLOAD,
    CUI_ICON_UPLOAD,
    CUI_ICON_FILE,
    CUI_ICON_FOLDER,
    CUI_ICON_FOLDER_OPEN,
    CUI_ICON_IMAGE,
    CUI_ICON_LINK,
    CUI_ICON_EXTERNAL_LINK,
    CUI_ICON_LOG_OUT,
    CUI_ICON_LOG_IN,
    CUI_ICON_ARROW_RIGHT,
    CUI_ICON_ARROW_LEFT,
    CUI_ICON_ARROW_UP,
    CUI_ICON_ARROW_DOWN,
    CUI_ICON_ARROW_UP_RIGHT,
    CUI_ICON_REFRESH_CW,
    CUI_ICON_ROTATE_CCW,
    CUI_ICON_FILTER,
    CUI_ICON_SLIDERS_HORIZONTAL,
    CUI_ICON_GRIP_VERTICAL,
    CUI_ICON_LAYOUT_DASHBOARD,
    CUI_ICON_CHART_BAR,
    CUI_ICON_CHART_LINE,
    CUI_ICON_CHART_PIE,
    CUI_ICON_INBOX,
    CUI_ICON_SEND,
    CUI_ICON_MESSAGE_SQUARE,
    CUI_ICON_BOOKMARK,
    CUI_ICON_TAG,
    CUI_ICON_ZAP,
    CUI_ICON_SPARKLES,
    CUI_ICON_SHIELD,
    CUI_ICON_CREDIT_CARD,
    CUI_ICON_GLOBE,
    CUI_ICON_MAP_PIN,
    CUI_ICON_PHONE,
    CUI_ICON_PLAY,
    CUI_ICON_PAUSE,
    CUI_ICON_SQUARE_TERMINAL,
    CUI_ICON_CODE,
    CUI_ICON_TERMINAL,
    CUI_ICON_COMMAND,
    CUI_ICON_KEYBOARD,
    CUI_ICON_SAVE,
    CUI_ICON_SHARE_2,
    CUI_ICON_CLOUD,
    CUI_ICON_DATABASE,
    CUI_ICON_SERVER,
    CUI_ICON_CPU,
    CUI_ICON_WIFI,
    CUI_ICON_BATTERY,
    CUI_ICON_VOLUME_2,
    CUI_ICON_VOLUME_X,
    CUI_ICON_MIC,
    CUI_ICON_CAMERA,
    CUI_ICON_VIDEO,
    CUI_ICON_MUSIC,
    CUI_ICON_PALETTE,
    CUI_ICON_TYPE,
    CUI_ICON_BOLD,
    CUI_ICON_ITALIC,
    CUI_ICON_UNDERLINE,
    CUI_ICON_ALIGN_LEFT,
    CUI_ICON_LIST,
    CUI_ICON_LIST_CHECKS,
    CUI_ICON_GRID_3X3,
    CUI_ICON_MAXIMIZE_2,
    CUI_ICON_MINIMIZE_2,
    CUI_ICON_MOVE,
    CUI_ICON_ZOOM_IN,
    CUI_ICON_ZOOM_OUT,
    CUI_ICON_UNDO_2,
    CUI_ICON_REDO_2,
    CUI_ICON_LOADER_CIRCLE,
    CUI_ICON_CIRCLE_DOT,
    CUI_ICON_DOT,
    CUI_ICON_PLUS_CIRCLE,
    CUI_ICON_PACKAGE,
    CUI_ICON_BOX,
    CUI_ICON_LAYERS,
    CUI_ICON_GIT_BRANCH,
    CUI_ICON_ACTIVITY,
    CUI_ICON_TRENDING_UP,
    CUI_ICON_TRENDING_DOWN,
    CUI_ICON_DOLLAR_SIGN,
    CUI_ICON_SHOPPING_CART,
    CUI_ICON_WALLET,
    CUI_ICON_BRIEFCASE,
    CUI_ICON_BUILDING_2,
    CUI_ICON_FLAG,
    CUI_ICON_GIFT,
    CUI_ICON_AWARD,
    CUI_ICON_THUMBS_UP,
    CUI_ICON_THUMBS_DOWN,
    CUI_ICON_SMILE,
    CUI_ICON_AT_SIGN,
    CUI_ICON_HASH,
    CUI_ICON_PERCENT,
    CUI_ICON_PAPERCLIP,
    CUI_ICON_PRINTER,
    CUI_ICON_SCISSORS,
    CUI_ICON_CLIPBOARD,
    CUI_ICON_FILE_TEXT,
    CUI_ICON_NOTEBOOK_PEN,
    CUI_ICON_SQUARE_PEN,
    CUI_ICON_BADGE_CHECK,
    CUI_ICON_CIRCLE_USER,
    CUI_ICON_USER_PLUS,
    CUI_ICON_KEY_ROUND,
    CUI_ICON_FINGERPRINT,
    CUI_ICON_BUG,
    CUI_ICON_ROCKET,
    CUI_ICON_TARGET,
    CUI_ICON_COMPASS,
    CUI_ICON_HISTORY,
    CUI_ICON_ARCHIVE,
    CUI_ICON_CIRCLE,
    CUI_ICON_SQUARE_CHECK,
    CUI_ICON_SQUARE,
    CUI_ICON_SKIP_BACK,
    CUI_ICON_SKIP_FORWARD,
    CUI_ICON_SHUFFLE,
    CUI_ICON_REPEAT,
    CUI_ICON_RADIO,
    CUI_ICON_AUDIO_LINES,
};

static bool point_in_hexagon(cui_vec2 const pts[6], float px, float py) {
  // quick check inside rectangle
  if (pts[3].x > px || pts[0].x < px || pts[1].y < py || pts[5].y > py) {
    return false;
  }
  float const dy = pts[1].y - pts[0].y;
  float const edge_dx = (pts[1].x - pts[0].x) * (py - pts[0].y) / dy;
  float const dx_right = px - pts[0].x;
  if (edge_dx < dx_right) {
    return false;
  }
  if (edge_dx > -dx_right) {
    return false;
  }
  float const dx_left = px - pts[3].x;
  if (edge_dx > dx_left) {
    return false;
  }
  if (edge_dx < -dx_left) {
    return false;
  }
  return true;
}

typedef struct {
  float center_x, center_y, scale;
} flower_size;

typedef struct {
  SymbolCount count;  // number of symbols per petal
  float symbol_scale;
  // we need to support Khmer language with 70+ letters.
  char *symbols[6][7];  // up to 7 symbols per petal
  char *current_symbol;
  int current_petal;
  int clicked_index;  // -1 means no hexagon clicked
  cui_color clicked_color;
} flower_state;

static inline flower_size get_flower_size(cui_rect *r) {
  float const size = fmin(r->w, r->h);
  float const scale = size / 3.0;
  float const center_x = r->x + r->w / 2.0;
  float const center_y = r->y + r->h / 2.0;

  return (flower_size){
      .center_x = center_x, .center_y = center_y, .scale = scale};
}

static inline void flower_scale(cui_vec2 dst[6], cui_vec2 const petals[6],
                                flower_size const *flower) {
  for (int i = 0; i < 6; i++) {
    dst[i].x = flower->center_x + petals[i].x * flower->scale;
    dst[i].y = flower->center_y + petals[i].y * flower->scale;
  }
}

static void paint_flower(cui_ctx *ui, cui_rect r, void *user) {
  flower_state const *s = (flower_state *)user;
  flower_size const flower = get_flower_size(&r);
  float const symbol_scale = flower.scale * s->symbol_scale;
  cui_vec2 pts[6];
  for (int i = 0; i < 6; i++) {
    flower_scale(pts, g_petals[i], &flower);
    float const t = cui_animate_spring(
        ui, i, s->clicked_index == i ? 1.0f : 0.0f, 0.2f, 0.0f);
    cui_color fill = cui_mix(cui_color_of(ui, CUI_COLOR_SURFACE_MUTED),
                             cui_color_of(ui, s->clicked_color), t);
    cui_draw_polygon(ui, pts, 6, fill);

    cui_rect icon_rc = {.x = pts[3].x,
                        .y = pts[4].y,
                        .w = (pts[0].x - pts[3].x),
                        .h = (pts[1].y - pts[4].y)};
    switch (s->count) {
      case COUNT_ONE:
        cui_draw_icon(ui, s->symbols[i][0], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        break;
      case COUNT_FOUR:
        icon_rc.h /= 4;
        icon_rc.w /= 4;
        icon_rc.x += icon_rc.w * 1.5;
        icon_rc.y += icon_rc.h * 0.5;
        cui_draw_icon(ui, s->symbols[i][0], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        icon_rc.x -= icon_rc.w * 0.75;
        icon_rc.y += icon_rc.h;
        cui_draw_icon(ui, s->symbols[i][1], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        icon_rc.x += icon_rc.w * 1.5;

        cui_draw_icon(ui, s->symbols[i][2], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        icon_rc.x -= icon_rc.w * 0.75;
        icon_rc.y += icon_rc.h;
        cui_draw_icon(ui, s->symbols[i][3], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        break;
      case COUNT_SEVEN:
        icon_rc.h /= 4;
        icon_rc.w /= 4;
        icon_rc.x += icon_rc.w * 1.5;
        icon_rc.y += icon_rc.h * 0.5;
        cui_draw_icon(ui, s->symbols[i][0], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        icon_rc.y += icon_rc.h;
        cui_draw_icon(ui, s->symbols[i][1], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        icon_rc.y += icon_rc.h;
        cui_draw_icon(ui, s->symbols[i][2], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);

        icon_rc.y -= icon_rc.h * 1.5;
        icon_rc.x -= icon_rc.w;
        cui_draw_icon(ui, s->symbols[i][3], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);
        icon_rc.x += icon_rc.w * 2;
        cui_draw_icon(ui, s->symbols[i][4], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);

        icon_rc.x -= icon_rc.w * 2;
        icon_rc.y += icon_rc.h;
        cui_draw_icon(ui, s->symbols[i][5], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);

        icon_rc.x += icon_rc.w * 2;
        cui_draw_icon(ui, s->symbols[i][6], icon_rc, symbol_scale,
                      CUI_COLOR_FOREGROUND);

        break;

      default:
        break;
    }
  }
  cui_draw_icon(ui, s->current_symbol, r, symbol_scale, CUI_COLOR_FOREGROUND);
}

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
    cui_rect r_heart = {.x = r.x + i * (h + 10), .y = r.y, .w = h, .h = h};
    draw_heart(ui, (cui_vec2){.x = r.x + h * 0.5 + i * (h + 10), .y = h * 0.7},
               1.3, color);
  }
}
static flower_state create_flower_state(LevelInfo const *level_info) {
  int const len_symbols = (sizeof(all_symbols) / sizeof(*all_symbols));
  int indices[len_symbols];
  for (int i = 0; i != len_symbols; ++i) {
    indices[i] = i;
  }

  uint32_t const cur_idx = ranval(&g_random_state) % len_symbols;
  SymbolCount const count = level_info->symbol_count;
  flower_state ret = {
      .count = count,
      .symbol_scale = level_info->symbol_scale,
      .clicked_index = -1,
      .current_symbol = all_symbols[cur_idx],
      .clicked_color = CUI_COLOR_ACCENT,
  };
  for (int petal_idx = 0; petal_idx != 6; ++petal_idx) {
    for (int item_idx = 0; item_idx != count; ++item_idx) {
      int random_idx = 0;
      do {
        random_idx = random_int(&g_random_state, 0, len_symbols - 1);
      } while (random_idx == cur_idx);
      ret.symbols[petal_idx][item_idx] = all_symbols[random_idx];
    }
  }
  int const random_idx = random_int(&g_random_state, 0, 6 * count - 1);
  div_t const random_pos = div(random_idx, 6);
  ret.symbols[random_pos.rem][random_pos.quot] = all_symbols[cur_idx];
  ret.current_petal = random_pos.rem;
  return ret;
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
  LevelInfo level_info = {};
  LevelIterator level_iter = {.current_set = g_levels_easy};
  if (!iter_levels(&level_info, &level_iter)) {
    goto next_screen;  // why would anyone pass us 0 levels?
  }

  flower_state state = create_flower_state(&level_info);
  int hearts = 3;
  float seconds_passed = 0.0f;
  float seconds_total = level_info.timeout_s;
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
          if (!iter_levels(&level_info, &level_iter)) {
            goto next_screen;
          }
          seconds_total = level_info.timeout_s;
          if (level_info.add_heart) {
            hearts = hearts >= 3 ? hearts : hearts + 1;
          }
          state = create_flower_state(&level_info);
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
  return screen_end;
}