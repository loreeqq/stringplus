#ifndef CHAR_WRITER_H

#define CHAR_WRITER_H

#include <stdarg.h>
#include <stdint.h>

#include "s21_sprintf.h"

void write_string(Specs_sprintf* spec, va_list* args, char** ptr_str,
                  int* written_count);
void write_percent_and_character(Specs_sprintf* spec, va_list* args,
                                 char** ptr_str, int* written_count);
void write_pointer(Specs_sprintf* spec, va_list* args, char** ptr_str,
                   int* written_count);

int convert_pointer_to_string(uintptr_t value, char* out);
void add_padding(int need_padding_count, char** ptr_str, int* written_count);
void copy_buffer_to_core(int len_after_precision, char** ptr_str,
                         const char* str_buffer, int* written_count);

#endif
