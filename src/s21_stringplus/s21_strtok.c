#include "../s21_string.h"

char* s21_strtok(char* str, const char* delim) {
  static char* ptr = S21_NULL;
  static char* last_ptr = S21_NULL;

  s21_size distance = 0;
  char* start = S21_NULL;
  int flag = 1;

  if (str != S21_NULL) {
    ptr = str;
    last_ptr = s21_strchr(str, '\0') + 1;
  }

  while (distance == 0) {
    if (last_ptr == ptr) {
      flag = 0;
    }
    start = ptr;
    distance = s21_strcspn(ptr, delim);
    ptr[distance] = '\0';
    ptr = s21_strchr(ptr, '\0') + 1;
  }

  return (flag) ? start : S21_NULL;
}
