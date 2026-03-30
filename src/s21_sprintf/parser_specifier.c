#include <limits.h>
#include <stdarg.h>
#include <stdio.h>

#include "../s21_string.h"
#include "char_specifier.h"
#include "float_specifier.h"
#include "integer_nums/int_specifier.h"
#include "s21_sprintf.h"

char* s21_full_parser_specifier(char* ptr_format, Specs_sprintf* spec,
                                va_list* args, char** ptr_str,
                                int* written_count) {
  char* tmp = ptr_format;
  tmp = s21_int_specifier(tmp, spec, args, ptr_str, written_count);
  if (!spec->spec_detected)
    tmp = s21_float_specifier(tmp, spec, args, ptr_str, written_count);
  if (!spec->spec_detected)
    tmp = s21_char_specifier(tmp, spec, args, ptr_str, written_count);
  if (!spec->spec_detected)
    tmp = s21_ptr_percent_specifier(tmp, spec, args, ptr_str, written_count);
  return tmp;
}
