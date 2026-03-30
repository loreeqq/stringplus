#include "../s21_string.h"

char* s21_find_substring(const char* haystack, const char* needle);

int s21_check_substring_match(const char* haystack, const char* needle,
                              s21_size needle_len, s21_size prefix);

char* s21_strstr(const char* haystack, const char* needle) {
  char* result = S21_NULL;

  if (*needle == '\0') {
    result = (char*)haystack;
  } else if (haystack && *haystack != '\0') {
    result = s21_find_substring(haystack, needle);
  }

  return result;
}

char* s21_find_substring(const char* haystack, const char* needle) {
  char* result = S21_NULL;

  s21_size needle_len = s21_strlen(needle);
  s21_size haystack_len = s21_strlen(haystack);

  for (s21_size i = 0; i <= haystack_len - needle_len; ++i) {
    if (haystack[i] == needle[0]) {
      if (s21_check_substring_match(haystack, needle, needle_len, i)) {
        result = (char*)(haystack + i);
        break;
      }
    }
  }

  return result;
}

int s21_check_substring_match(const char* haystack, const char* needle,
                              s21_size needle_len, s21_size prefix) {
  int found = 1;

  for (s21_size j = 0; j < needle_len && found; j++) {
    if (haystack[prefix + j] != needle[j]) {
      found = 0;
    }
  }

  return found;
}
