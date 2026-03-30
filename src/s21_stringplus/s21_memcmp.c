#include "../s21_string.h"

int s21_memcmp(const void* str1, const void* str2, s21_size n) {
  int result = 0;
  for (s21_size i = 0; i < n; i++) {
    if (*((char*)(str1 + i)) != *((char*)(str2 + i))) {
      result = *((char*)(str1 + i)) - *((char*)(str2 + i));
      i = n;
    }
  }
  return result;
}
