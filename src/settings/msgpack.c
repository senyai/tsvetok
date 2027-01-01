#include <stdbool.h>
#include <string.h>

#include "../byte_buffer.h"

// NULL - no memory, valid printer to the begining of the extended area
static NOINLINE uint8_t *bb_extend(ByteBuf *b, size_t size) {
  uint8_t *cur_end = b->data + b->size;
  if (b->size + size <= b->cap) {
    b->size += size;
    return cur_end;
  }
  size_t newcap = b->cap ? b->cap : 64;
  while (newcap < b->size + size) {
    newcap *= 2;
  }
  uint8_t *p = (uint8_t *)realloc(b->data, newcap);
  if (!p) {
    return NULL;
  }
  b->data = p;
  b->cap = newcap;
  cur_end = b->data + b->size;
  b->size += size;
  return cur_end;
}

//
// Writers
//

bool NOINLINE put_str(ByteBuf *buf, char const str[], uint32_t size) {
  uint8_t *data;
  if (size < 32) {
    data = bb_extend(buf, 1 + size);
    if (!data) {
      return false;
    }
    data[0] = 0xa0 | size;
    data += 1;
  } else if (size < 256) {
    uint8_t *data = bb_extend(buf, 2 + size);
    if (!data) {
      return false;
    }
    data[0] = 0xd9;  // 0xd9 - str 8
    data[1] = size;
    data += 2;
  } else {
    return false;
  }
  memcpy(data, str, size);
  return true;
}

bool put_cstr(ByteBuf *buf, char const str[]) {
  return put_str(buf, str, strlen(str));
}

static NOINLINE bool put_byte(ByteBuf *buf, uint8_t byte) {
  uint8_t *data = bb_extend(buf, 1);
  if (!data) {
    return false;
  }
  data[0] = byte;
  return true;
}

static NOINLINE bool put1(ByteBuf *buf, uint8_t header, uint8_t value) {
  uint8_t *data = bb_extend(buf, 2);
  if (!data) {
    return false;
  }
  data[0] = header;
  data[1] = value;
  return true;
}

static NOINLINE bool put2(ByteBuf *buf, uint8_t header, uint16_t value) {
  uint8_t *data = bb_extend(buf, 3);
  if (!data) {
    return false;
  }
  data[0] = header;
  data[1] = ((uint8_t *)(&value))[1];
  data[2] = ((uint8_t *)(&value))[0];
  return true;
}

static NOINLINE bool put4(ByteBuf *buf, uint8_t header, uint32_t value) {
  uint8_t *data = bb_extend(buf, 5);
  if (!data) {
    return false;
  }
  data[0] = header;
  data[1] = ((uint8_t *)(&value))[3];
  data[2] = ((uint8_t *)(&value))[2];
  data[3] = ((uint8_t *)(&value))[1];
  data[4] = ((uint8_t *)(&value))[0];
  return true;
}

bool put_nil(ByteBuf *buf) { return put_byte(buf, '\xc0'); }

bool put_bool(ByteBuf *buf, bool value) {
  return put_byte(buf, value ? '\xc3' : '\xc2');
}

bool put_uint32(ByteBuf *buf, uint32_t value) {
  if (value < 128) {
    return put_byte(buf, value);
  }
  if (value < 0x100) {
    return put1(buf, 0xcc, (uint8_t)value);  // 0xcc = uint 8
  }
  if (value < 0x10000) {
    return put2(buf, 0xcd, (uint16_t)value);  // 0xcd - uint 16
  }
  return put4(buf, 0xce, value);  // 0xce - uint 32
}

bool put_int32(ByteBuf *buf, int32_t value) {
  if (value < 128 && value >= -32) {
    return put_byte(buf, value);
  }
  if (value == (int8_t)value) {
    return put1(buf, 0xd0, (uint8_t)value);  // 0xd0 = int 8
  }
  if (value == (int16_t)value) {
    return put2(buf, 0xd1, (uint16_t)value);  // 0xd1 - int 16
  }
  return put4(buf, 0xd2, value);  // 0xd2 - int 32
}

bool put_dict(ByteBuf *buf, uint32_t size) {
  if (size < 15) {
    return put_byte(buf, size | 0x80);
  }
  if (size < 0x10000) {
    return put2(buf, 0xde, (uint16_t)size);
  }
  return put4(buf, 0xdf, size);
}

bool put_array(ByteBuf *buf, uint32_t size) {
  if (size < 15) {
    return put_byte(buf, size | 0x90);
  }
  if (size < 0x10000) {
    return put2(buf, 0xdc, (uint16_t)size);
  }
  return put4(buf, 0xdd, size);
}

//
// Readers
//

typedef union {
  uint16_t u16;
  int16_t i16;
  uint8_t b[2];
} int16_bytes_union;

typedef union {
  uint16_t u32;
  int16_t i32;
  uint8_t b[4];
} int32_bytes_union;

bool get_map(uint32_t dict_size[1], uint32_t buffer_pos[1],
             uint8_t const src[restrict], uint32_t src_size) {
  if (*buffer_pos + 1 > src_size) {
    return false;
  }
  src += *buffer_pos;
  uint8_t cur_byte = src[0];
  if (0x80 <= cur_byte && cur_byte <= 0x8f) {
    *dict_size = cur_byte & 0x7f;
    ++*buffer_pos;
    return true;
  }
  if (cur_byte == 0xde) {  // map 16
    if (*buffer_pos + 2 > src_size) {
      return false;
    }
    int16_bytes_union u;
    u.b[0] = src[2];
    u.b[1] = src[1];
    *buffer_pos += 3;
    *dict_size = u.u16;
    return true;
  }
  if (cur_byte == 0xdf) {  // map 32
  }
  return false;  // not supported as should never be needed
}

bool get_str(uint8_t const **str_ptr, uint32_t *str_size, uint32_t *buffer_pos,
             uint8_t const *src, uint32_t src_size) {
  if (*buffer_pos + 1 > src_size) {
    return false;
  }
  src += *buffer_pos;
  uint8_t cur_byte = src[0];

  if (0xa0 <= cur_byte && cur_byte <= 0xbf) {  // fixstr
    *str_size = cur_byte - 0xa0;
    *buffer_pos += 1 + *str_size;
    *str_ptr = src + 1;
    return *buffer_pos < src_size;
  }
  if (cur_byte == 0xd9) {  // 0xd9 - str 8
    if (*buffer_pos + 2 >= src_size) {
      return false;
    }
    *str_size = src[1];
    *str_ptr = src + 1;
    *buffer_pos += 2 + *str_size;
    return *buffer_pos < src_size;
  }
  return false;
}

bool get_bool(bool *value, uint32_t *buffer_pos, uint8_t const *src,
              uint32_t src_size) {
  if (*buffer_pos + 1 > src_size) {
    return false;
  }
  switch (src[*buffer_pos]) {
    case 0xc2:
      *buffer_pos += 1;
      *value = false;
      return true;
    case 0xc3:
      *buffer_pos += 1;
      *value = true;
      return true;
    default:
      return false;
  }
}

bool get_uint32(uint32_t *value, uint32_t *buffer_pos, uint8_t const *src,
                uint32_t src_size) {
  if (*buffer_pos + 1 > src_size) {
    return false;
  }
  src += *buffer_pos;
  uint8_t cur_byte = src[0];

  if (cur_byte <= 0x7f) {  // positive fixint
    *value = cur_byte;
    *buffer_pos += 1;
    return true;
  }
  if (cur_byte == 0xcc) {  // uint 8
    if (*buffer_pos + 2 > src_size) {
      return false;
    }
    *value = src[1];
    *buffer_pos += 2;
    return true;
  }
  if (cur_byte == 0xcd) {  // uint 16
    if (*buffer_pos + 3 > src_size) {
      return false;
    }
    int16_bytes_union u;
    u.b[0] = src[2];
    u.b[1] = src[1];
    *value = u.u16;
    *buffer_pos += 3;
    return true;
  }
  if (cur_byte == 0xce) {  // uint 32
    if (*buffer_pos + 5 > src_size) {
      return false;
    }
    int32_bytes_union u;
    u.b[0] = src[4];
    u.b[1] = src[3];
    u.b[2] = src[2];
    u.b[3] = src[1];
    *value = u.u32;
    *buffer_pos += 5;
    return true;
  }

  return false;
}

bool get_int32(int32_t *value, uint32_t *buffer_pos, uint8_t const *src,
               uint32_t src_size) {
  if (*buffer_pos + 1 > src_size) {
    return false;
  }
  src += *buffer_pos;
  uint8_t cur_byte = src[0];

  if (cur_byte <= 0x7f && (int8_t)cur_byte >= -32) {  // positive fixint
    *value = cur_byte;
    *buffer_pos += 1;
    return true;
  }
  if (cur_byte == 0xd0) {  // int 8
    if (*buffer_pos + 2 > src_size) {
      return false;
    }
    *value = src[1];
    *buffer_pos += 2;
    return true;
  }
  if (cur_byte == 0xd1) {  // int 16
    if (*buffer_pos + 3 > src_size) {
      return false;
    }
    int16_bytes_union u;
    u.b[0] = src[2];
    u.b[1] = src[1];
    *value = u.i16;
    *buffer_pos += 3;
    return true;
  }
  if (cur_byte == 0xd2) {  // int 32
    if (*buffer_pos + 5 > src_size) {
      return false;
    }
    int32_bytes_union u;
    u.b[0] = src[4];
    u.b[1] = src[3];
    u.b[2] = src[2];
    u.b[3] = src[1];
    *value = u.i32;
    *buffer_pos += 5;
    return true;
  }

  return false;
}