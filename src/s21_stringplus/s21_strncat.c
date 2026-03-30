// #include <stdalign.h>

#include "../s21_string.h"

char* s21_strncat(char* dest, const char* src, s21_size n) {
  char* pointer_dest = dest;

  while (*dest != '\0') dest++;

  s21_size i = 0;

  while (i < n && *src != '\0') {
    *dest++ = *src++;
    i++;
  }

  *dest = '\0';

  return pointer_dest;
}
