#include "../s21_string.h"

char* s21_strpbrk(const char* str1, const char* str2) {
  char* result = S21_NULL;

  for (int i = 0; str1[i]; ++i) {
    for (int j = 0; str2[j]; ++j) {
      if (str1[i] == str2[j]) {
        result = (char*)(str1 + i);
        break;
      }
    }
    if (result) break;
  }

  return result;
}
