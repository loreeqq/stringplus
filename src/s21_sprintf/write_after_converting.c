#include "s21_sprintf.h"
#include "write_after_convertering.h"

int s21_body_is_zero(const char* s) {
  int result = 1;

  if (s == 0 || s[0] == '\0') {
    result = 1;
  } else {
    for (int i = 0; s[i] != '\0'; i++) {
      if (s[i] != '0') {
        result = 0;
        break;
      }
    }
  }

  return result;
}

int writer_extract_leading_sign(const char* buffer, int length,
                                const char** body, int* body_len,
                                int* body_has_leading_sign,
                                char* leading_sign) {
  int changed = 0;

  *body = buffer;
  *body_len = length;
  *body_has_leading_sign = 0;
  *leading_sign = '\0';

  if (*body != 0 && ((*body)[0] == '-' || (*body)[0] == '+')) {
    *body_has_leading_sign = 1;
    *leading_sign = (*body)[0];
    (*body)++;
    if (*body_len > 0) (*body_len)--;
    changed = 1;
  }

  return changed;
}

int writer_calc_sign(Specs_sprintf* spec, int body_has_leading_sign,
                     int* sign_len, char* sign_ch) {
  int used = 0;

  *sign_len = 0;
  *sign_ch = '\0';

  if (!body_has_leading_sign) {
    int is_signed = (spec->specifier == 'd' || spec->specifier == 'i' ||
                     spec->specifier == 'f' || spec->specifier == 'g' ||
                     spec->specifier == 'e');
    if (is_signed) {
      if (spec->negative) {
        *sign_len = 1;
        *sign_ch = '-';
        used = 1;
      } else if (spec->plus_sign) {
        *sign_len = 1;
        *sign_ch = '+';
        used = 1;
      }
    }
  }

  return used;
}

int writer_calc_prefix(Specs_sprintf* spec, const char* body, int body_len,
                       int* prefix_len, char* prefix0, char* prefix1) {
  int used = 0;

  *prefix_len = 0;
  *prefix0 = '\0';
  *prefix1 = '\0';

  int digits_is_empty = (body == 0 || body[0] == '\0');
  int digits_is_single_zero =
      (!digits_is_empty && body[0] == '0' && body[1] == '\0');
  int is_zero_value = (digits_is_empty || digits_is_single_zero);

  if (spec->flag_hash) {
    if (spec->specifier == 'o') {
      if (!digits_is_single_zero || (spec->precision == 0 && body_len == 0)) {
        *prefix_len = 1;
        *prefix0 = '0';
        used = 1;
      }
    } else if (spec->specifier == 'x' || spec->specifier == 'X') {
      if (!is_zero_value) {
        *prefix_len = 2;
        *prefix0 = '0';
        *prefix1 = (spec->specifier == 'X') ? 'X' : 'x';
        used = 1;
      }
    }
  }

  return used;
}

int writer_calc_padding(Specs_sprintf* spec, int body_has_leading_sign,
                        int sign_len, int prefix_len, int body_len,
                        int ignore_zero_on_precision, int* core_len,
                        int* pad_len, int* use_zero_padding) {
  int precision_blocks_zero = 0;

  *core_len =
      (body_has_leading_sign ? 1 : 0) + sign_len + prefix_len + body_len;

  *pad_len = 0;
  if (spec->width > *core_len) *pad_len = spec->width - *core_len;

  precision_blocks_zero = (ignore_zero_on_precision && spec->precision != -1);
  *use_zero_padding =
      (!spec->left_align && spec->zero_pad && !precision_blocks_zero);

  return *core_len;
}

int writer_put_repeat(char** ptr_str, int n, char ch) {
  int added = 0;

  for (int i = 0; i < n; i++) {
    *(*ptr_str)++ = ch;
    added++;
  }

  return added;
}

int writer_put_signs(char** ptr_str, int body_has_leading_sign,
                     char leading_sign, int sign_len, char sign_ch) {
  int added = 0;

  if (body_has_leading_sign) {
    *(*ptr_str)++ = leading_sign;
    added++;
  }
  if (sign_len) {
    *(*ptr_str)++ = sign_ch;
    added++;
  }

  return added;
}

int writer_put_prefix(char** ptr_str, int prefix_len, char prefix0,
                      char prefix1) {
  int added = 0;

  if (prefix_len) {
    *(*ptr_str)++ = prefix0;
    added++;
    if (prefix_len == 2) {
      *(*ptr_str)++ = prefix1;
      added++;
    }
  }

  return added;
}

int writer_put_body(char** ptr_str, const char* body) {
  int added = 0;

  if (body != 0) {
    for (int i = 0; body[i] != '\0'; i++) {
      *(*ptr_str)++ = body[i];
      added++;
    }
  }

  return added;
}

int write_after_converting_impl(char** ptr_str, const char* buffer,
                                Specs_sprintf* spec, int length,
                                int ignore_zero_on_precision) {
  int temp_counter = 0;
  const char* body = buffer;
  int body_len = length;

  int body_has_leading_sign = 0;
  char leading_sign = '\0';

  int sign_len = 0;
  char sign_ch = '\0';

  int prefix_len = 0;
  char prefix0 = '\0', prefix1 = '\0';

  int core_len = 0;
  int pad_len = 0;
  int use_zero_padding = 0;

  writer_extract_leading_sign(buffer, length, &body, &body_len,
                              &body_has_leading_sign, &leading_sign);
  writer_calc_sign(spec, body_has_leading_sign, &sign_len, &sign_ch);
  writer_calc_prefix(spec, body, body_len, &prefix_len, &prefix0, &prefix1);

  writer_calc_padding(spec, body_has_leading_sign, sign_len, prefix_len,
                      body_len, ignore_zero_on_precision, &core_len, &pad_len,
                      &use_zero_padding);

  if (!spec->left_align && !use_zero_padding) {
    temp_counter += writer_put_repeat(ptr_str, pad_len, ' ');
  }

  temp_counter += writer_put_signs(ptr_str, body_has_leading_sign, leading_sign,
                                   sign_len, sign_ch);
  temp_counter += writer_put_prefix(ptr_str, prefix_len, prefix0, prefix1);

  if (use_zero_padding) {
    temp_counter += writer_put_repeat(ptr_str, pad_len, '0');
  }

  temp_counter += writer_put_body(ptr_str, body);

  if (spec->left_align) {
    temp_counter += writer_put_repeat(ptr_str, pad_len, ' ');
  }
  return temp_counter;
}

int write_after_converting_int(char** ptr_str, const char* buffer,
                               Specs_sprintf* spec, int length) {
  return write_after_converting_impl(ptr_str, buffer, spec, length, 1);
}

int write_after_converting_float(char** ptr_str, const char* buffer,
                                 Specs_sprintf* spec, int length) {
  return write_after_converting_impl(ptr_str, buffer, spec, length, 0);
}
