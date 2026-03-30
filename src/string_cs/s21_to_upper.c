#include "../s21_string.h"

void* s21_to_upper(const char* str) {
  s21_size length = s21_strlen(str);
  char* new_string = malloc(sizeof(char) * (length + 1));
  char* ptr = new_string;
  s21_memcpy(new_string, str, length + 1);
  while (*ptr) {
    *ptr = (*ptr >= 'a' && *ptr <= 'z') ? *ptr - 32 : *ptr;
    ptr++;
  }
  *ptr = '\0';

  return new_string;
}
