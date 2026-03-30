#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

#include "../s21_string.h"
#include "char_writer.h"
#include "s21_sprintf.h"

char* s21_char_specifier(char* ptr_format, Specs_sprintf* spec, va_list* args,
                         char** ptr_str, int* written_count) {
  char* tmp = ptr_format;
  spec->specifier = '\0';

  switch (*tmp) {
    case 'c': {
      spec->specifier = 'c';
      spec->spec_detected = 1;
      write_percent_and_character(spec, args, ptr_str, written_count);
      tmp++;
      break;
    }

    case 's': {
      spec->specifier = 's';
      spec->spec_detected = 1;
      write_string(spec, args, ptr_str, written_count);
      tmp++;
      break;
    }

    default:
      break;
  }

  return tmp;
}

char* s21_ptr_percent_specifier(char* ptr_format, Specs_sprintf* spec,
                                va_list* args, char** ptr_str,
                                int* written_count) {
  char* tmp = ptr_format;
  spec->specifier = '\0';

  switch (*tmp) {
    case '%': {
      spec->spec_detected = 1;
      spec->specifier = '%';
      write_percent_and_character(spec, args, ptr_str, written_count);
      tmp++;
      break;
    }

    case 'p': {
      spec->spec_detected = 1;
      spec->specifier = 'p';
      write_pointer(spec, args, ptr_str, written_count);
      tmp++;
      break;
    }

    default:
      break;
  }
  return tmp;
}
