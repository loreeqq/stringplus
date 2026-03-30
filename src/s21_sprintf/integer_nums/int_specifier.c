#include "int_specifier.h"

#include <stdarg.h>
#include <stdio.h>

#include "../../s21_string.h"
#include "../parser_specifier.h"
#include "../s21_sprintf.h"
#include "../write_after_convertering.h"
#include "values_processing.h"

char* s21_int_specifier(char* ptr_format, Specs_sprintf* spec, va_list* args,
                        char** ptr_str, int* written_count) {
  char* tmp = ptr_format;
  spec->specifier = '\0';
  spec->negative = 0;
  spec->upper = 0;
  int temp_count = 0;
  char num_buffer[64] = {
      0};  // Для записи числа в строку, хватит для %d, %u, %x, %o

  switch (*tmp) {
    case 'd':
    case 'u':
    case 'i':
      spec->spec_detected = 1;
      spec->specifier = *tmp;
      temp_count = int_to_string(args, spec, num_buffer);
      int written =
          write_after_converting_int(ptr_str, num_buffer, spec, temp_count);
      *written_count += written;
      tmp++;
      break;

    case 'o':
      spec->specifier = *tmp;
      spec->spec_detected = 1;
      temp_count = oct_to_string(args, spec, num_buffer);
      *written_count +=
          write_after_converting_int(ptr_str, num_buffer, spec, temp_count);
      tmp++;
      break;

    case 'x':
    case 'X':
      spec->upper = (*tmp == 'X');
      spec->specifier = *tmp;
      spec->spec_detected = 1;
      temp_count = hex_to_string(args, spec, num_buffer);
      *written_count +=
          write_after_converting_int(ptr_str, num_buffer, spec, temp_count);
      tmp++;
      break;

    default:
      break;
  }

  return tmp;
}

int int_to_string(va_list* args, Specs_sprintf* spec, char* buffer) {
  int i = 0;
  int zero_case = 0;

  if (spec->specifier == 'd' || spec->specifier == 'i') {
    long long value = 0;
    signed_int_type_converter(&value, args, spec);
    i = processing_value_signed(value, zero_case, spec, buffer, i);

  } else if (spec->specifier == 'u') {
    unsigned long long value = 0;
    value = unsigned_int_type_converter(args, spec);
    i = processing_value_u(value, zero_case, spec, buffer, i);
  }

  return i;
}

int oct_to_string(va_list* args, Specs_sprintf* spec, char* buffer) {
  unsigned long long value;
  int i = 0;
  int result = 0;

  value = unsigned_int_type_converter(args, spec);

  if (value == 0) {
    buffer[i++] = '0';
  } else {
    while (value != 0) {
      buffer[i++] = (value % 8) + '0';
      value = value / 8;
    }
  }

  buffer[i] = '\0';
  reverse_string(buffer, i);
  result = i;

  return result;
}

int hex_to_string(va_list* args, Specs_sprintf* spec, char* buffer) {
  int i = 0;
  unsigned long long value;
  int result = 0;

  value = unsigned_int_type_converter(args, spec);

  if (value == 0) {
    buffer[i++] = '0';
  } else {
    while (value > 0) {
      int remainder = value % 16;

      if (remainder < 10) {
        buffer[i++] = remainder + '0';
      } else if (spec->upper) {
        buffer[i++] = remainder - 10 + 'A';
      } else if (!spec->upper) {
        buffer[i++] = remainder - 10 + 'a';
      }

      value /= 16;
    }
  }

  buffer[i] = '\0';
  reverse_string(buffer, i);
  result = i;

  return result;
}
