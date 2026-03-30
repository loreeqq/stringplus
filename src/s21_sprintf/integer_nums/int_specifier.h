#include <stdarg.h>

#include "../../s21_string.h"
#include "../s21_sprintf.h"

#ifndef INT_SPECIFIER_H

#define INT_SPECIFIER_H

char* s21_int_specifier(char* ptr_format, Specs_sprintf* spec, va_list* args,
                        char** ptr_str, int* written_count);
int int_to_string(va_list* args, Specs_sprintf* spec, char* buffer);
int oct_to_string(va_list* args, Specs_sprintf* spec, char* buffer);
int hex_to_string(va_list* args, Specs_sprintf* spec, char* buffer);
int processing_value_u(unsigned long long value, int zero_case,
                       Specs_sprintf* spec, char* buffer, int i);
int processing_value_signed(long long value, int zero_case, Specs_sprintf* spec,
                            char* buffer, int i);
void reverse_string(char* str, int length);
void signed_int_type_converter(long long* value, va_list* args,
                               Specs_sprintf* spec);
unsigned long long unsigned_int_type_converter(va_list* args,
                                               Specs_sprintf* spec);
int write_after_parsing(char* temp_buffer, char** ptr_str, Specs_sprintf* spec,
                        int temp_count);
int write_prefix_and_padding(char** ptr_str, Specs_sprintf* spec,
                             char** temp_buffer, int temp_count);

#endif