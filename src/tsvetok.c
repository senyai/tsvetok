#include <cui/cui.h>
#include <cui/cui_app.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "settings/settings.h"
#include "utils.h"

ranctx g_random_state;
cui_vec2 g_petals[6][6];

#define PI 3.14159265358979323846f

extern double cui__plat_now(void);
tsvetok_settings g_settings;

int main(void) {
  tsvetok_settings_from_user_path_or_default(&g_settings);
  g_random_state = raninit(cui__plat_now());

  for (int i = 0; i < 6; i++) {
    // Calculate center of i-th hexagon (evenly distributed on circle, 60°
    // intervals)
    float hex_radius = 0.5f;
    float ring_radius = hex_radius * 1.7320508f;
    float angle = (PI / 6.0f) + i * (PI / 3.0f);
    float hx = ring_radius * cosf(angle);
    float hy = ring_radius * sinf(angle);

    // Generate 6 vertices of the hexagon
    cui_vec2 *pts = g_petals[i];
    for (int j = 0; j < 6; j++) {
      float a = j * (PI / 3.0f);
      pts[j].x = hx + hex_radius * cosf(a);
      pts[j].y = hy + hex_radius * sinf(a);
    }
  }

  cui_app *app = cui_app_create(&(cui_app_desc){
      .title = "Tsvetok 0.0.1",
      .app_id = "Tsvetok",
      .theme = (cui_theme_mode)g_settings.dark,
      .width = 1000,
      .height = 600,
      .fullscreen = g_settings.is_fullscreen,
      .placement = &g_settings.window,
      .accent = g_settings.accent,
  });
  if (!app) return 1;

  cui_font_add_system_fallback(cui_app_ui(app));

  screen_function_t current_screen = (screen_function_t)screen_start;
  while ((current_screen = current_screen(app))) {
  }

  bool is_fullscreen = cui_app_window_state(NULL) == CUI_WINDOW_FULLSCREEN;
  cui_window_placement current_window_placement;
  cui_app_placement(app, &current_window_placement);
  if (g_settings.updated ||
      memcmp(&current_window_placement, &g_settings.window,
             sizeof(cui_window_placement)) != 0 ||
      is_fullscreen != g_settings.is_fullscreen) {
    g_settings.window = current_window_placement;
    g_settings.is_fullscreen = is_fullscreen;
    tsvetok_settings_to_user_path(&g_settings);
  }

  cui_app_destroy(app);
  return 0;
}
