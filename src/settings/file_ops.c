#include <stdio.h>
#include <stdlib.h>

char *read_file(long *size_out, const char path[]) {
  char *buffer = NULL;
  FILE *fp = fopen(path, "rb");
  if (!fp) return NULL;

  if (fseek(fp, 0, SEEK_END) != 0) {
    goto finish;
  }

  long size = ftell(fp);
  if (size < 0 || fseek(fp, 0, SEEK_SET) != 0) {
    goto finish;
  }

  buffer = malloc((size_t)size);
  if (!buffer) {
    goto finish;
  }

  size_t n = fread(buffer, 1, (size_t)size, fp);
  if (n != (size_t)size || ferror(fp)) {
    free(buffer);
    buffer = NULL;
    goto finish;
  }
  *size_out = size;
finish:
  fclose(fp);
  return buffer; /* caller must free() */
}