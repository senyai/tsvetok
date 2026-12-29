#include <cui/cui.h>
#include <cui/cui_app.h>
#include <stdio.h>
#include <string.h>

#include "settings/settings.h"
#include "utils.h"

extern tsvetok_settings g_settings;
cui_color cui__tone_color(cui_ctx *ui, cui_tone tone);

void *screen_start(cui_app *app) {
  cui_ctx *ui = cui_app_ui(app);
  cui_set_accent(ui, g_settings.accent);
  char level_str[256];
  cui_theme_get(cui_app_ui(app))->font_scale = 1.5f;
  int language = 0;
  int accent = g_settings.accent;
  if (strcmp(g_settings.language, "en") == 0) {
    language = 0;
  } else if (strcmp(g_settings.language, "ru") == 0) {
    language = 1;
  }
  cui_set_theme(ui, g_settings.dark ? CUI_THEME_DARK : CUI_THEME_LIGHT);
  bool settings_changed = false;

  while (cui_app_frame(app)) {
    ui = cui_app_ui(app);
    cui_column(ui, .width = CUI_FILL, .height = CUI_FILL,
               .bg = CUI_COLOR_BACKGROUND,
               .align = CUI_ALIGN_CENTER,  //.justify = CUI_JUSTIFY_CENTER,
               .gap = 26, .pad = 30) {
      cui_row(ui, .gap = 10, .align = CUI_ALIGN_BASELINE, .width = CUI_FILL) {
        cui_heading(ui, "Tsvetok", 2);
        cui_spacer(ui);
        // language select
        cui_label(ui, "Language");
        static const char *language_labels[] = {"English", "Russian"};
        if (cui_select(ui, "lang", language_labels,
                       sizeof(language_labels) / sizeof(*language_labels),
                       (int *)(&language))) {
          char *lang = (char[]){'e', 'n', '\0', '\0'};
          switch (language) {
            case 1:
              lang = (char[]){'r', 'u', '\0', '\0'};
              break;
          }
          memcpy(g_settings.language, lang, sizeof(g_settings.language));
          settings_changed = true;
        }
        // theme button
        if (cui_icon_button(ui, g_settings.dark ? CUI_ICON_SUN : CUI_ICON_MOON,
                            .size = CUI_SIZE_SM, .tooltip = "Switch theme")) {
          g_settings.dark = !g_settings.dark;
          cui_set_theme(ui, g_settings.dark ? CUI_THEME_DARK : CUI_THEME_LIGHT);
          settings_changed = true;
        }
        // accent select
        cui_label(ui, "Accent");
        static const char *accents_labels[] = {"Neutral", "Violet", "Blue",
                                               "Green",   "Amber",  "Orange",
                                               "Coral",   "Rose"};
        if (cui_select(ui, "theme", accents_labels,
                       sizeof(accents_labels) / sizeof(*accents_labels),
                       &accent)) {
          cui_set_accent(ui, accent);
          g_settings.accent = accent;
          settings_changed = true;
        }
      }  // top row end
      cui_separator(ui);
      cui_row(ui, .width = CUI_FILL, .height = CUI_FILL) {
        cui_column(ui, .width = CUI_FILL, .gap = 10,
                   .align = CUI_ALIGN_CENTER) {
          cui_markdown(ui, 0, "### Text");
          if (cui_button(ui, "Start", .size = CUI_SIZE_LG,
                         .color = cui__tone_color(ui, CUI_TONE_SUCCESS))) {
            return screen_tsvetok;
          }
          static const char *sections[] = {"Easy", "Normal", "Hard", "Custom"};
          static int difficulty = 1;
          cui_tabs(ui, "#difficulty", sections, 4, &difficulty,
                   .variant = CUI_TABS_PILL);
        }
      }
    }
    if (cui_key_pressed(ui, CUI_KEY_F11)) {
      if (cui_app_window_state(NULL) == CUI_WINDOW_FULLSCREEN)
        cui_app_restore(NULL);
      else
        cui_app_fullscreen(NULL);
    }
    if (settings_changed) {
      printf("SAVING SETTINGS (accent=%d)\n", g_settings.accent);
      settings_changed = false;
      tsvetok_settings_to_user_path(&g_settings);
    }
  }
  return NULL;
}