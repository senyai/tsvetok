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
