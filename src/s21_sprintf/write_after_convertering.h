#ifndef WRITE_AFTER_CONVERTERING_H
#define WRITE_AFTER_CONVERTERING_H

#include "s21_sprintf.h"

int s21_body_is_zero(const char* s);

int writer_extract_leading_sign(const char* buffer, int length,
                                const char** body, int* body_len,
                                int* body_has_leading_sign, char* leading_sign);

int writer_calc_sign(Specs_sprintf* spec, int body_has_leading_sign,
                     int* sign_len, char* sign_ch);

int writer_calc_prefix(Specs_sprintf* spec, const char* body, int body_len,
                       int* prefix_len, char* prefix0, char* prefix1);

int writer_calc_padding(Specs_sprintf* spec, int body_has_leading_sign,
                        int sign_len, int prefix_len, int body_len,
                        int ignore_zero_on_precision, int* core_len,
                        int* pad_len, int* use_zero_padding);

int writer_put_repeat(char** ptr_str, int n, char ch);

int writer_put_signs(char** ptr_str, int body_has_leading_sign,
                     char leading_sign, int sign_len, char sign_ch);

int writer_put_prefix(char** ptr_str, int prefix_len, char prefix0,
                      char prefix1);

int writer_put_body(char** ptr_str, const char* body);

int write_after_converting_impl(char** ptr_str, const char* buffer,
                                Specs_sprintf* spec, int length,
                                int ignore_zero_on_precision);

int write_after_converting_int(char** ptr_str, const char* buffer,
                               Specs_sprintf* spec, int length);

int write_after_converting_float(char** ptr_str, const char* buffer,
                                 Specs_sprintf* spec, int length);

#endif