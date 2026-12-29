#pragma once
#include <stddef.h>  // size_t
#include <stdint.h>  // uint8_t
#include <stdlib.h>  // free

#if defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE /* fallback: empty, may not work */
#endif

typedef struct {
  uint8_t *data;
  size_t size;
  size_t cap;
} ByteBuf;

static NOINLINE void bb_free(ByteBuf *b) {
  free(b->data);
  b->data = NULL;
  b->size = b->cap = 0;
}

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
