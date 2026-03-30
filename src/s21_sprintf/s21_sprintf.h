#ifndef S21_SPRINTF_H
#define S21_SPRINTF_H
#include <stdio.h>
// %[флаги][ширина][.точность][длина]спецификатор
typedef struct {
  int left_align;  // '-'
  int plus_sign;   // '+'
  int space_sign;  // ' ' (пробел)
  int zero_pad;    // '0'
  int flag_hash;   // '#'

  // Ш-ирина и точность
  int width;      // минимальная ширина
  int precision;  // точность (-1 = не задана)

  // Модификаторы длины
  int short_h;        // %hd, %hu, %hx
  int long_l;         // %ld, %lf, %lu, %lg
  int long_long_ll;   // %lld, %llu
  int long_double_L;  // L для float
  int signed_flag;    // 1 значит "+"; -1 значит "-" ----

  // Спецификатор
  char specifier;  // %d %c %s и тд
  int upper;

  int negative;

  int spec_detected;  // для проверки нашли ли спецификатор

} Specs_sprintf;

#endif  // S21_SPRINTF_H
