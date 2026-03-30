#include "char_writer.h"

#include <stdio.h>
#include <stdlib.h>

#include "../s21_string.h"

void write_percent_and_character(Specs_sprintf* spec, va_list* args,
                                 char** ptr_str, int* written_count) {
  char out;

  if (spec->specifier == '%') {
    out = '%';
  } else {
    out = (char)va_arg(*args, int);
  }

  int padding = (spec->width > 1) ? (spec->width - 1) : 0;

  if (!spec->left_align) {
    add_padding(padding, ptr_str, written_count);
  }

  **ptr_str = out;
  (*ptr_str)++;
  (*written_count)++;

  if (spec->left_align) {
    add_padding(padding, ptr_str, written_count);
  }
}

void write_string(Specs_sprintf* spec, va_list* args, char** ptr_str,
                  int* written_count) {
  const char* str_arg = va_arg(*args, const char*);
  if (!str_arg) str_arg = "(null)";

  int string_len = s21_strlen(str_arg);

  int len_after_precision =
      (spec->precision > -1 && spec->precision < string_len) ? spec->precision
                                                             : string_len;

  int pad = spec->width - len_after_precision;
  if (pad < 0) pad = 0;

  if (!spec->left_align) {
    add_padding(pad, ptr_str, written_count);
  }

  copy_buffer_to_core(len_after_precision, ptr_str, str_arg, written_count);

  if (spec->left_align) {
    add_padding(pad, ptr_str, written_count);
  }
}

void write_pointer(Specs_sprintf* spec, va_list* args, char** ptr_str,
                   int* written_count) {
  void* p = va_arg(*args, void*);
  uintptr_t value = (uintptr_t)p;
  char buffer[2 + sizeof(uintptr_t) * 2 + 1];
  int len = convert_pointer_to_string(value, buffer);

  int pad = spec->width - len;
  if (pad < 0) pad = 0;

  if (!spec->left_align && !spec->zero_pad) {
    add_padding(pad, ptr_str, written_count);
    copy_buffer_to_core(len, ptr_str, buffer, written_count);
  } else if (!spec->left_align && spec->zero_pad) {
    **ptr_str = '0';
    (*ptr_str)++;
    (*written_count)++;
    **ptr_str = 'x';
    (*ptr_str)++;
    (*written_count)++;

    for (int i = 0; i < pad; i++) {
      **ptr_str = '0';
      (*ptr_str)++;
      (*written_count)++;
    }

    copy_buffer_to_core(len - 2, ptr_str, buffer + 2, written_count);
  } else {
    copy_buffer_to_core(len, ptr_str, buffer, written_count);
    add_padding(pad, ptr_str, written_count);
  }
}

int convert_pointer_to_string(uintptr_t value, char* out) {
  const char hex_digits[] = "0123456789abcdef";
  int i = 0;

  out[i++] = '0';
  out[i++] = 'x';

  if (value == 0) {
    out[i++] = '0';
  } else {
    char temp[sizeof(uintptr_t) * 2];
    int j = 0;

    while (value > 0) {
      temp[j++] = hex_digits[value & 0xF];
      value >>= 4;
    }
    while (j > 0) out[i++] = temp[--j];
  }

  out[i] = '\0';
  return i;
}

void copy_buffer_to_core(int len_after_precision, char** ptr_str,
                         const char* str_buffer, int* written_count) {
  for (int i = 0; i < len_after_precision; i++) {
    **ptr_str = str_buffer[i];
    (*ptr_str)++;
    (*written_count)++;
  }
}

void add_padding(int need_padding_count, char** ptr_str, int* written_count) {
  for (int i = 0; i < need_padding_count; i++) {
    **ptr_str = ' ';
    (*ptr_str)++;
    (*written_count)++;
  }
}
