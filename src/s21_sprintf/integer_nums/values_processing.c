#include "values_processing.h"

#include <stdarg.h>

#include "../s21_sprintf.h"

int processing_value_signed(long long value, int zero_case, Specs_sprintf* spec,
                            char* buffer, int i) {
  int digit_count = 0;
  spec->negative = 0;

  if (value == 0) {
    if (spec->precision == -1) {
      zero_case = 1;
    } else if (spec->precision == 0) {
      buffer[0] = '\0';
      i = 0;
    } else {
      for (int k = 0; k < spec->precision; k++) buffer[i++] = '0';
      buffer[i] = '\0';
    }
  } else {
    unsigned long long uvalue;

    if (value < 0) {
      spec->negative = 1;
      uvalue = (unsigned long long)(-(value + 1)) + 1;
    } else {
      uvalue = (unsigned long long)value;
    }

    while (uvalue != 0) {
      buffer[i++] = (char)((uvalue % 10) + '0');
      digit_count++;
      uvalue /= 10;
    }

    if (spec->precision != -1)
      precision_processing(spec, buffer, &i, digit_count);

    buffer[i] = '\0';
    reverse_string(buffer, i);
  }

  if (zero_case) {
    buffer[0] = '0';
    buffer[1] = '\0';
    i = 1;
  }

  return i;
}

int processing_value_u(unsigned long long value, int zero_case,
                       Specs_sprintf* spec, char* buffer, int i) {
  int digit_count = 0;

  if (value == 0) {
    if (spec->precision == -1) {
      zero_case = 1;
    } else if (spec->precision == 0) {
      buffer[0] = '\0';
      i = 0;
    } else {
      for (int k = 0; k < spec->precision; k++) buffer[i++] = '0';
      buffer[i] = '\0';
    }
  } else {
    while (value != 0) {
      buffer[i++] = (char)((value % 10) + '0');
      digit_count++;
      value /= 10;
    }

    if (spec->precision != -1)
      precision_processing(spec, buffer, &i, digit_count);

    buffer[i] = '\0';
    reverse_string(buffer, i);
  }

  if (zero_case) {
    buffer[0] = '0';
    buffer[1] = '\0';
    i = 1;
  }

  return i;
}

void signed_int_type_converter(long long* value, va_list* args,
                               Specs_sprintf* spec) {
  if (spec->short_h) {
    *value = (long long)(short)va_arg(*args, int);
  } else if (spec->long_l) {
    *value = (long long)va_arg(*args, long);
  } else if (spec->long_long_ll) {
    *value = va_arg(*args, long long);
  } else {
    *value = (long long)va_arg(*args, int);
  }
}

unsigned long long unsigned_int_type_converter(va_list* args,
                                               Specs_sprintf* spec) {
  unsigned long long result = 0;

  if (spec->short_h) {
    result = (unsigned short)va_arg(*args, unsigned int);
  } else if (spec->long_long_ll) {
    result = va_arg(*args, unsigned long long);
  } else if (spec->long_l) {
    result = va_arg(*args, unsigned long);
  } else {
    result = va_arg(*args, unsigned int);
  }

  return result;
}

int max(int a, int b) { return (a > b) ? a : b; }

void reverse_string(char* str, int length) {
  char* start = str;
  char* end = str + length - 1;
  while (start < end) {
    char temp = *start;
    *start = *end;
    *end = temp;
    start++;
    end--;
  }
}

void precision_processing(Specs_sprintf* spec, char* buffer, int* i,
                          int digit_count) {
  if (spec->precision == -1) return;
  int need_zeros = spec->precision - digit_count;
  if (need_zeros < 0) need_zeros = 0;
  for (int k = 0; k < need_zeros; k++) buffer[(*i)++] = '0';
}