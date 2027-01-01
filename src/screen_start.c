#include <cui/cui.h>
#include <cui/cui_app.h>
#include <stdio.h>
#include <string.h>

#include "flower.h"
#include "levels.h"
#include "settings/settings.h"
#include "utils.h"

extern tsvetok_settings g_settings;
cui_color cui__tone_color(cui_ctx *ui, cui_tone tone);
Game *g_cur_game = NULL;

void *screen_start(cui_app *app) {
  cui_ctx *ui = cui_app_ui(app);
  cui_set_accent(ui, g_settings.accent);
  cui_theme_get(cui_app_ui(app))->font_scale = 1.5f;
  int language = 0;
  int accent = g_settings.accent;
  if (strcmp(g_settings.language, "en") == 0) {
    language = 0;
  } else if (strcmp(g_settings.language, "ru") == 0) {
    language = 1;
  }
  cui_set_theme(ui, g_settings.dark ? CUI_THEME_DARK : CUI_THEME_LIGHT);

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
          g_settings.updated = true;
        }
        // theme button
        if (cui_icon_button(ui, g_settings.dark ? CUI_ICON_SUN : CUI_ICON_MOON,
                            .size = CUI_SIZE_SM, .tooltip = "Switch theme")) {
          g_settings.dark = !g_settings.dark;
          cui_set_theme(ui, g_settings.dark ? CUI_THEME_DARK : CUI_THEME_LIGHT);
          g_settings.updated = true;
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
          g_settings.updated = true;
        }
      }  // top row end
      cui_separator(ui);
      cui_row(ui, .width = CUI_FILL) {
        cui_column(ui, .width = CUI_FILL, .gap = 10, .align = CUI_ALIGN_CENTER,
                   .height = CUI_FILL) {
          cui_markdown(ui, 0, "### Text");
          cui_gap(ui, 50);
          if (cui_button(ui, "Start", .size = CUI_SIZE_LG,
                         .color = cui__tone_color(ui, CUI_TONE_SUCCESS))) {
            return (void *)screen_tsvetok;
          }
          cui_gap(ui, 50);
          static const char *sections[] = {"Easy", "Normal", "Hard", "Custom"};
          static int difficulty = 1;
          cui_tabs(ui, "#difficulty", sections, 4, &difficulty,
                   .variant = CUI_TABS_PILL);

          Game *current_game = (Game *)((const Game *[]){
              &g_game_easy, &g_game_normal, &g_game_hard})[difficulty];
          g_cur_game = current_game;
          int card_count = current_game->level_sets_count;
          cui_scroll(ui) {
            cui_kanban_begin(ui, "level_sets");
            cui_box(ui, .align = CUI_ALIGN_CENTER, .width = CUI_FILL) {
              /* Single column, simulating vertical list */
              if (cui_kanban_column_begin(ui, "", card_count,
                                          .dot = CUI_COLOR_ACCENT,
                                          .width = 770)) {
                // add_card("New", 10); /* "+" button in header */
              }
              for (int i = 0; i < card_count; i++) {
                LevelSet *ls = &current_game->level_sets[i];
                cui_kanban_card_begin(ui, i);

                cui_row(ui, .gap = 18) {
                  flower_state const state = {
                      .clicked_index = -1,
                      .symbols = {{CUI_ICON_HOUSE, CUI_ICON_BELL,
                                   CUI_ICON_BOOKMARK, CUI_ICON_TAG,
                                   CUI_ICON_GIFT, CUI_ICON_AWARD,
                                   CUI_ICON_ARCHIVE}},
                      .symbol_count = ls->level.symbol_count,
                      .symbol_scale = ls->level.symbol_scale,
                  };

                  cui_canvas(ui, "flower", CUI_PX(160), CUI_PX(160),
                             paint_petal_preview, &state, sizeof(state));

                  cui_box(ui, .dir = CUI_GRID, .columns = 4,
                          .min_column_width = 50, .gap = 18) {
                    cui_label(ui, "Level #");
                    cui_label(ui, "Symbols #");
                    cui_label(ui, "Symbol Scale");
                    cui_label(ui, "Add  ♥️");

                    double level_count_dbl = ls->level_count;
                    if (cui_number(ui, "lc", &level_count_dbl, 1, 60, .step = 1,
                                   .width = CUI_PX(120))) {
                      ls->level_count = level_count_dbl;
                    }
                    const char *symbol_counts[3] = {"1", "4", "7"};
                    int symbol_count_idx = 0;
                    switch (ls->level.symbol_count) {
                      case COUNT_ONE:
                        symbol_count_idx = 0;
                        break;
                      case COUNT_FOUR:
                        symbol_count_idx = 1;
                        break;
                      case COUNT_SEVEN:
                        symbol_count_idx = 2;
                        break;
                    }
                    if (cui_segmented(ui, "range", symbol_counts, 3,
                                      &symbol_count_idx, .size = CUI_SIZE_SM)) {
                      ls->level.symbol_count =
                          ((SymbolCount[]){COUNT_ONE, COUNT_FOUR,
                                           COUNT_SEVEN})[symbol_count_idx];
                    }
                    cui_tooltip(ui, "Another tooltip");

                    double symbol_scale = ls->level.symbol_scale;
                    if (cui_number(ui, "scale", &symbol_scale, 0.01, 1.0,
                                   .decimals = 2)) {
                      ls->level.symbol_scale = symbol_scale;
                    }
                    cui_checkbox(ui, "Yes", &ls->level.add_heart);
                    cui_tooltip(ui,
                                "Add heart at the begining of the level set");
                  }
                  cui_kanban_card_end(ui);
                }
              }

              cui_kanban_column_end(ui);

              cui_kanban_move m;
              if (cui_kanban_end(ui, &m)) {
                /* m.card = dragged card id, m.from_column, m.to_column,
                 * m.to_index
                 */
                /* Update your data array based on m */
                // move_card(m.from_column, m.to_column, m.to_index);
              }
            }
          }
        }
      }
    }
    if (cui_key_pressed(ui, CUI_KEY_F11)) {
      if (cui_app_window_state(NULL) == CUI_WINDOW_FULLSCREEN)
        cui_app_restore(NULL);
      else
        cui_app_fullscreen(NULL);
    }
  }
  return NULL;
}