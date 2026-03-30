#include "../s21_string.h"

char* s21_strchr(const char* str, int c) {
  char* result = S21_NULL;
  char ch = (char)c;

  while (result == S21_NULL) {
    if (*str == ch) {
      result = (char*)str;
    }
    if (*str == '\0') {
      break;
    }
    str++;
  }

  return result;
}
