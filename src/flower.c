#include "flower.h"

#include <stdlib.h>

#include "utils.h"

extern cui_vec2 g_petals[6][6];
extern ranctx g_random_state;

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

bool point_in_hexagon(cui_vec2 const pts[6], float px, float py) {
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

#if defined(_MSC_VER)
#define MUST_INLINE static __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#define MUST_INLINE static inline __attribute__((always_inline))
#else
#define MUST_INLINE static inline
#endif

MUST_INLINE void paint_petal(cui_ctx *ui, SymbolCount count,
                             char *const symbols[7], cui_vec2 const pts[6],
                             cui_color fill, float symbol_scale) {
  cui_draw_polygon(ui, pts, 6, fill);

  cui_rect icon_rc = {.x = pts[3].x,
                      .y = pts[4].y,
                      .w = (pts[0].x - pts[3].x),
                      .h = (pts[1].y - pts[4].y)};

  switch (count) {
    case COUNT_ONE:
      cui_draw_icon(ui, symbols[0], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      break;
    case COUNT_FOUR:
      icon_rc.h /= 4;
      icon_rc.w /= 4;
      icon_rc.x += icon_rc.w * 1.5;
      icon_rc.y += icon_rc.h * 0.5;
      cui_draw_icon(ui, symbols[0], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      icon_rc.x -= icon_rc.w * 0.75;
      icon_rc.y += icon_rc.h;
      cui_draw_icon(ui, symbols[1], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      icon_rc.x += icon_rc.w * 1.5;

      cui_draw_icon(ui, symbols[2], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      icon_rc.x -= icon_rc.w * 0.75;
      icon_rc.y += icon_rc.h;
      cui_draw_icon(ui, symbols[3], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      break;
    case COUNT_SEVEN:
      icon_rc.h /= 4;
      icon_rc.w /= 4;
      icon_rc.x += icon_rc.w * 1.5;
      icon_rc.y += icon_rc.h * 0.5;
      cui_draw_icon(ui, symbols[0], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      icon_rc.y += icon_rc.h;
      cui_draw_icon(ui, symbols[1], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      icon_rc.y += icon_rc.h;
      cui_draw_icon(ui, symbols[2], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);

      icon_rc.y -= icon_rc.h * 1.5;
      icon_rc.x -= icon_rc.w;
      cui_draw_icon(ui, symbols[3], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);
      icon_rc.x += icon_rc.w * 2;
      cui_draw_icon(ui, symbols[4], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);

      icon_rc.x -= icon_rc.w * 2;
      icon_rc.y += icon_rc.h;
      cui_draw_icon(ui, symbols[5], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);

      icon_rc.x += icon_rc.w * 2;
      cui_draw_icon(ui, symbols[6], icon_rc, symbol_scale,
                    CUI_COLOR_FOREGROUND);

      break;

    default:
      break;
  }
}

void paint_petal_preview(cui_ctx *ui, cui_rect r, void *user) {
  cui_draw_rect(ui, r, CUI_CORNERS(10), CUI_COLOR_BACKGROUND);
  flower_state const *s = (flower_state *)user;
  flower_size flower = get_flower_size(&r);
  flower.scale *= 3.0;
  float const symbol_scale = flower.scale * s->symbol_scale;
  cui_vec2 pts[6] = {
      {.x = 0.5, .y = 0.0},          {.x = 0.25, .y = 0.4330127},
      {.x = -0.25, .y = 0.4330127},  {.x = -0.50, .y = 0.0},
      {.x = -0.25, .y = -0.4330127}, {.x = 0.25, .y = -0.4330127},
  };
  flower_scale(pts, pts, &flower);
  paint_petal(ui, s->symbol_count, s->symbols[0], pts, CUI_COLOR_SURFACE_MUTED,
              symbol_scale);
}

void paint_flower(cui_ctx *ui, cui_rect r, void *user) {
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
    paint_petal(ui, s->symbol_count, s->symbols[i], pts, fill, symbol_scale);
  }
  cui_draw_icon(ui, s->current_symbol, r, symbol_scale, CUI_COLOR_FOREGROUND);
}

flower_state create_flower_state(LevelInfo const level_info[1]) {
  int const len_symbols = sizeof(all_symbols) / sizeof(*all_symbols);

  uint32_t const cur_idx = ranval(&g_random_state) % len_symbols;
  int const symbol_count = (int)level_info->symbol_count;
  flower_state ret = {
      .symbol_count = symbol_count,
      .symbol_scale = level_info->symbol_scale,
      .clicked_index = -1,
      .current_symbol = all_symbols[cur_idx],
      .clicked_color = CUI_COLOR_ACCENT,
  };
  for (int petal_idx = 0; petal_idx != 6; ++petal_idx) {
    for (int item_idx = 0; item_idx != symbol_count; ++item_idx) {
      uint32_t random_idx = 0;
      do {
        random_idx = random_uint32(&g_random_state, 0, len_symbols - 1);
      } while (random_idx == cur_idx);
      ret.symbols[petal_idx][item_idx] = all_symbols[random_idx];
    }
  }
  uint32_t const random_idx =
      random_uint32(&g_random_state, 0, 6 * symbol_count - 1);
  div_t const random_pos = div(random_idx, 6u);
  ret.symbols[random_pos.rem][random_pos.quot] = all_symbols[cur_idx];
  ret.current_petal = random_pos.rem;
  return ret;
}