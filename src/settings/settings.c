
#include "settings.h"

#include <cui/cui.h>
#include <stdio.h>
#include <string.h>

#include "msgpack.h"

static NOINLINE void bb_free(ByteBuf *b) {
  free(b->data);
  b->data = NULL;
  b->size = b->cap = 0;
}

bool tsvetok_settings_to_bytes(ByteBuf *dst, tsvetok_settings const *settings) {
  return put_dict(dst, 11) && put_cstr(dst, "dark") &&
         put_bool(dst, settings->dark) && put_cstr(dst, "is_fullscreen") &&
         put_bool(dst, settings->is_fullscreen) &&
         put_cstr(dst, "last_used_difficulty") &&
         put_cstr(dst, settings->last_used_difficulty) &&
         put_cstr(dst, "language") && put_cstr(dst, settings->language) &&
         put_cstr(dst, "accent") && put_uint32(dst, settings->accent) &&
         put_cstr(dst, "x") && put_int32(dst, settings->window.x) &&
         put_cstr(dst, "y") && put_int32(dst, settings->window.y) &&
         put_cstr(dst, "width") && put_int32(dst, settings->window.width) &&
         put_cstr(dst, "height") && put_int32(dst, settings->window.height) &&
         put_cstr(dst, "state") && put_int32(dst, settings->window.state) &&
         put_cstr(dst, "has_position") &&
         put_bool(dst, settings->window.has_position);
}

static bool get_cstr(char str_out[restrict], uint32_t str_out_size,
                     uint32_t buffer_pos[1], uint8_t const src[restrict],
                     uint32_t src_size) {
  uint8_t const *str_ptr;
  uint32_t str_size;
  if (!get_str(&str_ptr, &str_size, buffer_pos, src, src_size)) {
    return false;
  }
  if (str_size >= str_out_size) {
    return false;
  }
  memcpy(str_out, str_ptr, str_size);
  str_out[str_size] = '\x00';
  return true;
}

static inline int *get_settings_int32s(uint8_t const *str_ptr,
                                       uint32_t str_size,
                                       tsvetok_settings *settings) {
  if (str_size == 1) {
    if (str_ptr[0] == 'x') {
      return &settings->window.x;
    }
    if (str_ptr[0] == 'y') {
      return &settings->window.y;
    }
  } else if (str_size == 5 && memcmp(str_ptr, "width", 5) == 0) {
    return &settings->window.width;
  } else if (str_size == 6 && memcmp(str_ptr, "height", 6) == 0) {
    return &settings->window.height;
  }
  return NULL;
}

static inline bool *get_settings_bools(uint8_t const *str_ptr,
                                       uint32_t str_size,
                                       tsvetok_settings *settings) {
  if (str_size == 4 && memcmp(str_ptr, "dark", 4) == 0) {
    return &settings->dark;
  }
  if (str_size == 13 && memcmp(str_ptr, "is_fullscreen", 13) == 0) {
    return &settings->is_fullscreen;
  }
  if (str_size == 12 && memcmp(str_ptr, "has_position", 12) == 0) {
    return &settings->window.has_position;
  }
  return NULL;
}

bool tsvetok_settings_from_bytes(tsvetok_settings settings[1],
                                 uint8_t const src[restrict],
                                 uint32_t src_size) {
  uint32_t buffer_pos = 0;
  unsigned int dict_size;
  if (!get_map(&dict_size, &buffer_pos, src, src_size)) {
    return false;
  }
  if (dict_size > 0xff) {
    return false;
  }
  uint8_t const *str_ptr;
  uint32_t str_size;
  for (uint32_t item_idx = 0; item_idx != dict_size; ++item_idx) {
    if (!get_str(&str_ptr, &str_size, &buffer_pos, src, src_size)) {
      return false;
    }
    bool *where_bool;
    if ((where_bool = get_settings_bools(str_ptr, str_size, settings))) {
      if (!get_bool(where_bool, &buffer_pos, src, src_size)) {
        return false;
      }
      continue;
    }
    if (str_size == 20 && memcmp(str_ptr, "last_used_difficulty", 20) == 0) {
      if (!get_cstr(settings->last_used_difficulty, 4, &buffer_pos, src,
                    src_size)) {
        return false;
      }
      continue;
    }
    if (str_size == 8 && memcmp(str_ptr, "language", 8) == 0) {
      if (!get_cstr(settings->language, 4, &buffer_pos, src, src_size)) {
        return false;
      }
      continue;
    }
    if (str_size == 5 && memcmp(str_ptr, "state", 5) == 0) {
      int state;
      if (!get_int32(&state, &buffer_pos, src, src_size)) {
        return false;
      }
      settings->window.state = (cui_window_state)state;
      continue;
    }
    if (str_size == 6 && memcmp(str_ptr, "accent", 6) == 0) {
      uint32_t accent_u32;
      if (!get_uint32(&accent_u32, &buffer_pos, src, src_size)) {
        return false;
      }
      settings->accent = (uint16_t)accent_u32;
      continue;
    }
    int *where_i32;
    if ((where_i32 = get_settings_int32s(str_ptr, str_size, settings))) {
      if (!get_int32(where_i32, &buffer_pos, src, src_size)) {
        return false;
      }
      continue;
    }
    fwrite(str_ptr, 1, str_size, stderr);  // print unsupported value for debug
  }
  return true;
}

uint8_t *read_file(long size_out[1], const char path[restrict]);
char *get_user_save_dir(const char *app_name);

char *join(const char *dir, const char *name) {
  size_t dlen = strlen(dir);
  size_t nlen = strlen(name);

  size_t total = dlen + nlen + 1;
  char *out = malloc(total);
  if (!out) return NULL;

  memcpy(out, dir, dlen);
  size_t pos = dlen;
  memcpy(out + pos, name, nlen);
  out[pos + nlen] = '\0';
  return out;
}

static tsvetok_settings tsvetok_settings_default(void) {
  return (tsvetok_settings){.language = "en",
                            .last_used_difficulty = "nor",
                            .accent = CUI_ACCENT_NEUTRAL};
}

bool tsvetok_settings_to_user_path(tsvetok_settings const *settings) {
  ByteBuf buf = {.data=NULL};
  char *conf_path = 0;
  if (!tsvetok_settings_to_bytes(&buf, settings)) {
    goto error;
  }
  char *path = get_user_save_dir("tsvetok");
  if (!path) {  // memory error or no path is available which is bad.
    goto error;
  }
  conf_path = join(path, "tsvetok.msgpack");
  free(path);
  if (!conf_path) {  // likely memory error
    goto error;
  }

  FILE *out = fopen(conf_path, "wb");
  if (!out) {
    goto error;
  }
  fwrite(buf.data, 1, buf.size, out);
  fclose(out);
  fprintf(stderr, "saved %s\n", conf_path);
error:
  bb_free(&buf);
  free(conf_path);
  return false;
}
// returns false when config file is incorrect or configuration path is missing
// the settings will be valid either way
bool tsvetok_settings_from_user_path_or_default(tsvetok_settings *settings) {
  *settings = tsvetok_settings_default();
  char *path = get_user_save_dir("tsvetok");
  if (!path) {  // memory error or no path is available which is bad.
    return false;
  }
  char *conf_path = join(path, "tsvetok.msgpack");
  free(path);
  if (!conf_path) {  // likely memory error
    return false;
  }
  long cfg_size;
  uint8_t *file_content = read_file(&cfg_size, conf_path);
  fprintf(stderr, "loaded %s\n", conf_path);
  free(conf_path);
  if (!file_content) {  // treat it like file does not exists error
    *settings = tsvetok_settings_default();
    return true;
  }
  bool ret = tsvetok_settings_from_bytes(settings, file_content, cfg_size);
  free(file_content);
  return ret;
}
