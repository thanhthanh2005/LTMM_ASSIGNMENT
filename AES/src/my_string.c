#include "my_string.h"

int my_strlen(const char *str) {
  int length = 0;
  while (str[length] != '\0') {
    length++;
  }
  return length;
}

void my_cpy(void *dst, const void *src, size_t n) {
  unsigned char *d = (unsigned char *)dst;
  unsigned char *s = (unsigned char *)src;
  for (size_t i = 0; i < n; i++) {
    d[i] = s[i];
  }
}

int my_cmp(const void *dst, const void *src, size_t n) {
  unsigned char *d = (unsigned char *)dst;
  unsigned char *s = (unsigned char *)src;
  for (size_t i = 0; i < n; i++) {
    if (d[i] != s[i]) {
      return (int)d[i] - (int)s[i];
    }
  }
  return 0;
}