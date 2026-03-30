#include "parser_modifier.h"

#include <stdarg.h>

#include "s21_sprintf.h"

// %[флаги][ширина][.точность][длина]спецификатор
char* s21_parse_format_spec(char* ptr, Specs_sprintf* spec, va_list* args) {
  spec->precision = -1;
  char* tmp = ptr;
  tmp = s21_parse_flags(tmp, spec);
  tmp = s21_parse_width(tmp, spec, args);
  tmp = s21_parse_precision(tmp, spec, args);
  tmp = s21_parse_length_modifier(tmp, spec);
  s21_resolve_flag_conflicts(spec);
  return tmp;
}

char* s21_parse_flags(char* tmp, Specs_sprintf* spec) {
  int stop = 0;
  while (!stop) {
    switch (*tmp) {
      case '-':
        spec->left_align = 1;
        tmp++;
        break;

      case '+':
        spec->plus_sign = 1;
        tmp++;
        break;

      case ' ':
        spec->space_sign = 1;
        tmp++;
        break;

      case '0':
        spec->zero_pad = 1;
        tmp++;
        break;

      case '#':
        spec->flag_hash = 1;
        tmp++;
        break;

      default:
        stop = 1;
        break;
    }
  }
  return tmp;
}

char* s21_parse_width(char* tmp, Specs_sprintf* spec, va_list* args) {
  if (*tmp == '*') {
    spec->width = va_arg(*args, int);
    if (spec->width < 0) {
      spec->width = -spec->width;
      spec->left_align = 1;
    }
    tmp++;
  } else if (s21_is_digit(*tmp)) {
    spec->width = 0;
    while (s21_is_digit(*tmp)) {
      spec->width = spec->width * 10 + (*tmp - '0');
      tmp++;
    }
  }

  return tmp;
}

int s21_is_digit(int n) { return (n >= '0' && n <= '9'); }

char* s21_parse_precision(char* tmp, Specs_sprintf* spec, va_list* args) {
  if (*tmp == '.') {
    int precision_value = 0;
    tmp++;

    if (*tmp == '*') {
      precision_value = va_arg(*args, int);
      if (precision_value < 0) {
        spec->precision = -1;
      } else {
        spec->precision = precision_value;
      }
      tmp++;
    } else if (s21_is_digit(*tmp)) {
      spec->precision = 0;
      while (s21_is_digit(*tmp)) {
        spec->precision = spec->precision * 10 + (*tmp - '0');
        tmp++;
      }
    } else {
      spec->precision = 0;
    }
  }
  return tmp;
}

char* s21_parse_length_modifier(char* tmp, Specs_sprintf* spec) {
  switch (*tmp) {
    case 'h':
      spec->short_h = 1;
      tmp++;
      break;

    case 'l':
      tmp++;
      if (*tmp == 'l') {
        spec->long_long_ll = 1;
        tmp++;
      } else
        spec->long_l = 1;
      break;

    case 'L':
      spec->long_double_L = 1;
      tmp++;
      break;

    default:
      break;
  }

  return tmp;
}

void s21_resolve_flag_conflicts(Specs_sprintf* spec) {
  // '-' побеждает '0'
  if (spec->left_align && spec->zero_pad) {
    spec->zero_pad = 0;
  }

  // '+' побеждает пробел
  if (spec->plus_sign && spec->space_sign) {
    spec->space_sign = 0;
  }
}
