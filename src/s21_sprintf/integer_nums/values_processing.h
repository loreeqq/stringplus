#ifndef VALUES_PROCESSING_H

#define VALUES_PROCESSING_H

#include <stdarg.h>

#include "../s21_sprintf.h"

void precision_processing(Specs_sprintf* spec, char* buffer, int* i,
                          int digit_count);
int processing_value_signed(long long value, int zero_case, Specs_sprintf* spec,
                            char* buffer, int i);
int processing_value_u(unsigned long long value, int zero_case,
                       Specs_sprintf* spec, char* buffer, int i);
void signed_int_type_converter(long long* value, va_list* args,
                               Specs_sprintf* spec);
unsigned long long unsigned_int_type_converter(va_list* args,
                                               Specs_sprintf* spec);
int max(int a, int b);
void reverse_string(char* str, int length);

#endif