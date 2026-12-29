#include <cui/cui.h>
#include <cui/cui_app.h>
#include <stdio.h>

#include "utils.h"

void *screen_end(cui_app *app) {
  char level_str[256];
  while (cui_app_frame(app)) {
    cui_ctx *ui = cui_app_ui(app);

    cui_column(ui, .width = CUI_FILL, .height = CUI_FILL,
               .align = CUI_ALIGN_CENTER, .justify = CUI_JUSTIFY_CENTER,
               .gap = 26) {
      cui_heading(ui, "Finish", 2);
      snprintf(level_str, sizeof level_str, "Final level: %d",
               g_game_result.level);
      cui_heading(ui, level_str, 3);
      cui_row(ui, .gap = 13) {
        if (cui_button(ui, "Main screen", .variant = CUI_BUTTON_PRIMARY)) {
          return screen_start;
        }
        if (cui_button(ui, "Play again")) {
          return screen_tsvetok;
        }
        if (cui_button(ui, "Exit", .variant = CUI_BUTTON_DANGER)) {
          return NULL;
        }
      }
    }
  }
  return NULL;
}