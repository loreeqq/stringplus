#include "../s21_string.h"

void* s21_memcpy(void* dest, const void* src, s21_size n) {
  for (s21_size i = 0; i < n; i++) {
    *((char*)(dest + i)) = *((char*)src + i);
  }
  return dest;
}
