#include <cui/cui.h>
#include <cui/cui_app.h>
#include <math.h>

#include "utils.h"

ranctx g_random_state;
cui_vec2 g_petals[6][6];

#define PI 3.14159265358979323846f

extern double cui__plat_now(void);

int main(void) {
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
      .width = 600,
      .height = 600,
  });
  if (!app) return 1;

  cui_font_add_system_fallback(cui_app_ui(app));

  screen_function_t current_screen = screen_tsvetok;
  while (current_screen = current_screen(app)) {
  }

  cui_app_destroy(app);
  return 0;
}
