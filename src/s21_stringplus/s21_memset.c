#include "../s21_string.h"

void* s21_memset(void* src, int c, s21_size n) {
  for (s21_size i = 0; i < n; i++) {
    *((char*)(src + i)) = c;
  }
  return src;
}
