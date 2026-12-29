#include <stdbool.h>

#include "../byte_buffer.h"

bool put_array(ByteBuf *buf, uint32_t size);
bool put_str(ByteBuf *buf, char const str[], unsigned char size);
bool put_cstr(ByteBuf *buf, char const str[]);
bool put_nil(ByteBuf *buf);
bool put_bool(ByteBuf *buf, bool value);
bool put_uint32(ByteBuf *buf, uint32_t value);
bool put_int32(ByteBuf *buf, int32_t value);
bool put_dict(ByteBuf *buf, uint32_t size);
bool put_array(ByteBuf *buf, uint32_t size);

bool get_map(uint32_t *dict_size, uint32_t *buffer_pos, uint8_t const *src,
             uint32_t src_size);
bool get_str(uint8_t const **str_ptr, uint32_t *str_size, uint32_t *buffer_pos,
             uint8_t const *src, uint32_t src_size);
bool get_bool(bool *value, uint32_t *buffer_pos, uint8_t const *src,
              uint32_t src_size);
bool get_uint32(uint32_t *value, uint32_t *buffer_pos, uint8_t const *src,
                uint32_t src_size);
bool get_int32(int32_t *value, uint32_t *buffer_pos, uint8_t const *src,
               uint32_t src_size);
