#pragma once
#include <cui/cui_app.h>
#include <stdbool.h>

#include "../byte_buffer.h"

typedef struct {
  bool dark;
  bool is_fullscreen;
  cui_window_placement window;
  char last_used_difficulty[4];  // nul terminated string
  char language[4];              // nul terminated string
  uint16_t accent;
  bool updated;  // indicate that settings must be saved on close
} tsvetok_settings;

bool tsvetok_settings_to_user_path(tsvetok_settings const* settings);
bool tsvetok_settings_from_user_path_or_default(tsvetok_settings* settings);
