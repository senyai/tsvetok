#include <stdint.h>

typedef struct ranctx {
  uint32_t a, b, c, d;
} ranctx;

uint32_t ranval(ranctx x[1]) {
#define rot(x, k) (((x) << (k)) | ((x) >> (32 - (k))))
  uint32_t e = x->a - rot(x->b, 27);
  x->a = x->b ^ rot(x->c, 17);
  x->b = x->c + x->d;
  x->c = x->d + e;
  x->d = e + x->a;
  return x->d;
#undef rot
}

ranctx raninit(double seed) {
  union {
    double dbl;
    uint32_t u32[2];
  } utils;
  utils.dbl = seed;

  // using https://burtleburtle.net/bob/rand/smallprng.html
  ranctx state = {
      .a = 0xf1ea5eed,
      .b = utils.u32[0] ^ 0x1d73a38f,
      .c = utils.u32[1] ^ 0x2a9d1b10,
      .d = utils.u32[0],
  };

  for (int i = 0; i < 20; ++i) {
    ranval(&state);
  }
  return state;
}

uint32_t random_int(ranctx x[0], uint32_t min, uint32_t max) {
  uint32_t r = ranval(x);
  uint32_t range = max - min + 1u;
  if (range == 0u) {
    // full range is requested, impossible in tsvetok application
    return r;
  }

  uint32_t const rem = (uint32_t)((0xffffffff % range) + 1u) % range;

  if (rem == 0u) {
    /* range is a power of two: r & (range-1) is uniform */
    return min + (r & (range - 1u));
  }

  for (;;) {
    if (r >= rem) {
      return min + (r % range);
    }
    r = ranval(x);
  }
}
