#include "../s21_string.h"

void* s21_trim(const char* src, const char* trim_chars) {
  s21_size len_src = s21_strlen(src);

  s21_size start = 0;
  while (start < len_src && s21_strchr(trim_chars, src[start])) {
    start++;
  }

  s21_size end = len_src;
  while (end > start && s21_strchr(trim_chars, src[end - 1])) {
    end--;
  }

  s21_size new_len = end - start;
  char* new_string = malloc(sizeof(char) * (new_len + 1));
  char* ptr = new_string;

  s21_memcpy(ptr, src + start, new_len);
  ptr[new_len] = '\0';

  return new_string;
}
