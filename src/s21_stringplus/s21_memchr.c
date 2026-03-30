#include "../s21_string.h"

void* s21_memchr(const void* str, int ch, s21_size n) {
  const void* ptr_char;
  int flag = 0;
  for (s21_size i = 0; i < n; i++) {
    if (*((char*)(str + i)) == ch) {
      ptr_char = str + i;
      flag = 1;
      i = n;
    }
  }
  return (flag) ? (void*)ptr_char : S21_NULL;
}
