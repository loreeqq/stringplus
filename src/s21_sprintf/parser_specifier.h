#include <stdarg.h>

#include "s21_sprintf.h"

#ifndef PARSER_SPECIFIER_H

#define PARSER_SPECIFIER_H

char* s21_full_parser_specifier(char* ptr_format, Specs_sprintf* spec,
                                va_list* args, char** ptr_str,
                                int* written_count);
void reverse_string(char* str, int length);
#endif