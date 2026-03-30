#ifndef CHAR_SPECIFIER_H
#define CHAR_SPECIFIER_H

#include <stdarg.h>

#include "s21_sprintf.h"

char* s21_char_specifier(char* ptr_format, Specs_sprintf* spec, va_list* args,
                         char** ptr_str, int* written_count);
char* s21_ptr_percent_specifier(char* ptr_format, Specs_sprintf* spec,
                                va_list* args, char** ptr_str,
                                int* written_count);

#endif