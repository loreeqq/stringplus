#include "s21_sprintf.h"

#include <stdarg.h>
#include <stdio.h>

#include "../s21_string.h"
#include "parser_modifier.h"
#include "parser_specifier.h"

int s21_sprintf(char* str, const char* format, ...) {
  int result = 0;

  if (str != S21_NULL && format != S21_NULL) {
    va_list args;
    char* ptr_str = str;
    const char* ptr_format = format;
    int written_count = 0;
    va_start(args, format);

    while (*ptr_format != '\0') {
      if (*ptr_format == '%') {
        ptr_format++;

        Specs_sprintf spec = {0};

        ptr_format = s21_parse_format_spec((char*)ptr_format, &spec, &args);

        ptr_format = s21_full_parser_specifier((char*)ptr_format, &spec, &args,
                                               &ptr_str, &written_count);
      } else {
        *ptr_str = *ptr_format;
        ptr_str++;
        written_count++;
        ptr_format++;
      }
    }

    *ptr_str = '\0';
    va_end(args);
    result = written_count;
  } else {
    result = -1;
  }

  return result;
}

// Если буфер меньше, чем format, то программа просто остановится
