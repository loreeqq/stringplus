#include "../s21_string.h"

void* s21_insert(const char* src, const char* str, s21_size start_index) {
  s21_size len_str = s21_strlen(str);
  s21_size len_src = s21_strlen(src);
  char* new_string = malloc(sizeof(char) * (len_src + len_str + 1));
  char* ptr = new_string;
  s21_memcpy(ptr, src, start_index);
  s21_memcpy(ptr + start_index, str, len_str);
  s21_memcpy(ptr + start_index + len_str, src + start_index,
             len_src - start_index);
  ptr[len_src + len_str] = '\0';
  return new_string;
}
