#include "../s21_string.h"

s21_size s21_strcspn(const char* str1, const char* str2) {
  s21_size count = 0;

  while (str1[count]) {
    const char* c = str2;
    while (*c && *c != str1[count]) c++;
    if (*c) break;
    ++count;
  }

  return count;
}
