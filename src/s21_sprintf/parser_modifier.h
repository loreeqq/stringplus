#ifndef PARSER_MODIFIER_H

#define PARSER_MODIFIER_H
#include <stdarg.h>

#include "s21_sprintf.h"

char* s21_parse_flags(char* tmp, Specs_sprintf* spec);
char* s21_parse_width(char* tmp, Specs_sprintf* spec, va_list* args);
int s21_is_digit(int n);
char* s21_parse_precision(char* tmp, Specs_sprintf* spec, va_list* args);
void s21_resolve_flag_conflicts(Specs_sprintf* spec);
char* s21_parse_format_spec(char* ptr, Specs_sprintf* spec, va_list* args);
char* s21_parse_length_modifier(char* tmp, Specs_sprintf* spec);

#endif
