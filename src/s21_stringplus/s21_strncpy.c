#include "../s21_string.h"

char* s21_strncpy(char* dest, const char* src, s21_size n) {
  char* pointer_dest = dest;

  while (n > 0 && *src != '\0') {
    *dest++ = *src++;
    n--;
  }

  while (n > 0) {
    *dest++ = '\0';
    n--;
  }

  return pointer_dest;
}
