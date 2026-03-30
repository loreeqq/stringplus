#include "float_specifier.h"

#include <stdarg.h>
#include <stdio.h>

#include "../s21_string.h"
#include "integer_nums/values_processing.h"
#include "parser_specifier.h"
#include "s21_sprintf.h"
#include "write_after_convertering.h"

char* s21_float_specifier(char* ptr_format, Specs_sprintf* spec, va_list* args,
                          char** ptr_str, int* written_count) {
  int temp_written_count = 0;  // пока будет так
  char* tmp = ptr_format;
  spec->specifier = ' ';
  spec->upper = 0;
  long double value = 0.0f;  // переменная числа
  int precision = (spec->precision == -1) ? 6 : spec->precision;  // точность
  char buffer[32 +
              precision];  // число + его десятичная часть (то есть точность)
  switch (*tmp) {
    case 'f':
    case 'F':
      spec->specifier = 'f';
      spec->upper = (*tmp == 'F') ? 1 : 0;
      spec->spec_detected = 1;
      value = s21_check_specifier(
          spec, args);  // проверка на верный спецификатор в str_формате
      temp_written_count = detected_inf_nan(buffer, spec, value);
      temp_written_count = (temp_written_count == 0)
                               ? float_to_string(buffer, value, precision, spec)
                               : temp_written_count;
      *written_count += write_after_converting_float(ptr_str, buffer, spec,
                                                     temp_written_count);
      tmp++;
      break;  // пояснение: если инфинити и нан не найдены (длина не
              // изменилась), то мы запускаем флот_стринг

    case 'e':
    case 'E':
      spec->specifier = 'e';
      spec->upper = (*tmp == 'E') ? 1 : 0;
      spec->spec_detected = 1;
      value = s21_check_specifier(
          spec, args);  // проверка на верный спецификатор в str_формате
      temp_written_count = detected_inf_nan(buffer, spec, value);
      temp_written_count =
          (temp_written_count == 0)
              ? since_notation_string(buffer, value, precision, spec)
              : temp_written_count;
      *written_count += write_after_converting_float(ptr_str, buffer, spec,
                                                     temp_written_count);
      tmp++;
      break;

    case 'g':
    case 'G':
      spec->specifier = 'g';
      spec->upper = (*tmp == 'G') ? 1 : 0;
      spec->spec_detected = 1;
      precision = (spec->precision == 0) ? 1 : spec->precision;
      value = s21_check_specifier(
          spec, args);  // проверка на верный спецификатор в str_формате
      temp_written_count = detected_inf_nan(buffer, spec, value);
      temp_written_count =
          (temp_written_count == 0)
              ? shortest_path_g_spec(buffer, value, precision, spec)
              : temp_written_count;
      *written_count += write_after_converting_float(ptr_str, buffer, spec,
                                                     temp_written_count);
      tmp++;
      break;

    default:
      break;
  }
  return tmp;
}

long double s21_check_specifier(
    Specs_sprintf* spec,
    va_list* args) {  // проверка на спецификатор f lf Lf e E g G
  long double value = 0.0;
  if (spec->specifier == 'f') {
    if (spec->long_double_L) {
      long double Lf = va_arg(*args, long double);
      value = Lf;
    } else if (spec->long_l) {
      double lf = va_arg(*args, double);
      value = (long double)lf;
    } else {
      float f = va_arg(*args, double);
      value = (long double)f;
    }
  } else if (spec->specifier == 'g' || spec->specifier == 'e') {
    value = va_arg(*args, long double);
  }
  return value;
}

int float_to_string(char* buffer, long double value, int precision,
                    Specs_sprintf* spec) {
  char* ptr_buffer = buffer;
  spec->negative = (value < 0.0) ? 1 : 0;  // отрицательное число
  value = (spec->negative) ? -value : value;
  long long int whole_part = (long long int)(value + 0.001);  // целая часть
  long double float_part = value - whole_part;
  long long int decimal_part = 0;  // плав. точка без десятичной части
  int length = 0;
  int count_zero = counter_zero(
      float_part, precision);  // количество нулей после точки в начале

  for (int i = 0; i < precision + 1;
       i++) {  // прибавляю 1, чтобы смотреть для сокращения следующую цифру
    float_part *=
        10;  // превращение десятичной части в целую, с которой можно работать
  }

  decimal_part = (long long int)(float_part);
  s21_rouding_float(&whole_part, &decimal_part, precision, float_part / 10.0,
                    &count_zero);  // округляет

  if (precision != 0) {  // если нужно вообще выводить десятичную
    ptr_buffer = string_decimal_part(ptr_buffer, decimal_part, &length,
                                     count_zero);  // десятичная в строку
  }

  if (whole_part != 0) {
    ptr_buffer = to_string(ptr_buffer, whole_part, &length);  // целая
  } else {
    *(ptr_buffer++) = '0';
    length++;
  }

  reverse_string(buffer, length);
  *(ptr_buffer) = '\0';

  return length;
}

void s21_rouding_float(long long int* whole_part, long long int* decimal_part,
                       int precision, long double float_decimal_part,
                       int* count_zero) {
  float_decimal_part =
      float_decimal_part -
      (long double)(int)(double)
          float_decimal_part;  // это мусорная часть после плавующей точки
                               // которая нужна нам для того чтобы понять как
                               // округлять (в заметках)
  if (precision == 0 && *decimal_part % 10 >= 5) {
    *whole_part = *whole_part + 1;
  } else if (precision != 0) {
    if (*decimal_part % 10 > 5 ||
        ((*decimal_part % 10 == 5) &&
         ((float_decimal_part > 0.5) || (*decimal_part / 10 % 10 % 2 != 0)))) {
      *count_zero =
          ((*decimal_part / 10 % 10 == 9) || (*decimal_part / 10 % 10 == 0))
              ? *count_zero - 1
              : *count_zero;  // убирает лишние нули если вдруг 99 превратится в
                              // 100
      *decimal_part /= 10;
      *decimal_part = (precision == 1 && *decimal_part == 9)
                          ? 0
                          : *decimal_part + 1;  // 13.95 --> 14.0
      *whole_part = (precision == 1 && *decimal_part == 0)
                        ? *whole_part + 1
                        : *whole_part;  // 13.95 --> 14.0

    } else if (*decimal_part % 10 < 5) {
      *decimal_part /= 10;
    }
  }
}

char* to_string(char* ptr_buffer, int value,
                int* length) {  // переводит в строку все дело
  while (value != 0) {
    *(ptr_buffer++) = (char)(value % 10 + '0');
    *length = *length + 1;
    value /= 10;
  }
  return ptr_buffer;
}

int detected_inf_nan(char* ptr_buffer, Specs_sprintf* spec, long double value) {
  char inf[] = "inf";
  char nan[] = "nan";
  int length = 0;
  if (value == S21_INF) {
    for (int i = 0; i < 3; i++) {
      *(ptr_buffer++) = (spec->upper) ? inf[i] - 32 : inf[i];
    }
    length = 3;
    *(ptr_buffer) = '\0';
  } else if (value != value) {  // максимальный прикол nan не равен сам себе)
    for (int i = 0; i < 3; i++) {
      *(ptr_buffer++) = (spec->upper) ? nan[i] - 32 : nan[i];
    }
    length = 3;
    *(ptr_buffer) = '\0';
  }
  return length;
}

int since_notation_string(char* buffer, long double value, int precision,
                          Specs_sprintf* spec) {
  char* ptr_buffer = buffer;
  spec->negative = (value < 0.0) ? 1 : 0;  // проверка знака в начале
  value = (spec->negative) ? -value : value;
  int length = 0;              // длина
  int count_displacement = 0;  // сколько раз сместили
  int sign_displacement =
      0;  // (в какую сторону смещение) -1 если влево; 1 если вправо;
  long long int whole_part = (long long int)(value + 0.001);  // целая часть
  long long int decimal_part = 0;

  count_displacement =
      calculate_exponent(&value);  // считает количество смещений по простому
  sign_displacement = (count_displacement < 0) ? -1 : 1;  // знак смещения
  count_displacement =
      (count_displacement < 0) ? -count_displacement : count_displacement;
  whole_part = (long long int)(value + 0.001);

  long double float_decimal_part =
      value - (long double)(whole_part);  // не готовая десятичная
  int count_zero =
      counter_zero(float_decimal_part, precision);  // количество нулей

  for (int i = 0; i < precision + 1;
       i++) {  // часть как в флоте обычном (мб в функцию все запулить, чтобы не
               // было повторов)
    float_decimal_part *= 10;  //
  }  //

  decimal_part =
      (long long int)(float_decimal_part + 0.001);  // готовая десятичнчая

  s21_rouding_float(&whole_part, &decimal_part, precision,
                    float_decimal_part / 10.0, &count_zero);  // округляет
  ptr_buffer = to_string(ptr_buffer, count_displacement,
                         &length);  // число смещений выводится в любом случае
  ptr_buffer = string_notation(ptr_buffer, &length, count_displacement,
                               sign_displacement, spec);  // даже при точности 0

  if (precision != 0) {  // если нужно вообще выводить десятичную
    ptr_buffer = string_decimal_part(ptr_buffer, decimal_part, &length,
                                     count_zero);  // десятичная в строку
  }

  ptr_buffer = to_string(ptr_buffer, whole_part, &length);

  reverse_string(buffer, length);
  *(ptr_buffer) = '\0';

  return length;
}

char* string_notation(char* ptr_buffer, int* length, int count_displacement,
                      int sign_displacement, Specs_sprintf* spec) {
  if (count_displacement < 10) {
    *ptr_buffer++ = '0';
    *length = *length + 1;
    if (count_displacement == 0) {
      *ptr_buffer++ = '0';
      *length = *length + 1;
    }
  }
  *ptr_buffer++ = (sign_displacement >= 0) ? '+' : '-';  // знак смещения
  *ptr_buffer++ = (spec->upper) ? 'E' : 'e';
  *length = *length + 2;
  return ptr_buffer;
}

char* string_decimal_part(char* ptr_buffer, int decimal_part, int* length,
                          int count_zero) {  // общая функция для форматирования
                                             // в строку десятичную часть
  ptr_buffer = to_string(ptr_buffer, decimal_part, length);
  if (count_zero != 0) {  // добавляет нули после плав. точки
    for (int i = 0; i < count_zero; i++) {
      *ptr_buffer++ = '0';
      *length = *length + 1;
    }
  }  // кц

  if (decimal_part == 0 &&
      count_zero == 0) {  // если округление прошло с 1.9 до 2
    *ptr_buffer++ = '0';
    *length = *length + 1;
  }

  *(ptr_buffer)++ = '.';
  *length = *length + 1;
  return ptr_buffer;
}

int counter_zero(long double val, int precision) {
  int count_zero = 0;

  for (int i = 0; i < precision; i++) {
    if (((long long int)(val)) == 0 && ((long long int)(val * 10)) == 0) {
      count_zero++;
      val *= 10;
    }
  }
  return count_zero;  // считает так же
}

int shortest_path_g_spec(char* buffer, long double value, int precision,
                         Specs_sprintf* spec) {
  // из точности вычесть количество цифр в целом числе это и будет точностью у g
  char f_buffer[512] = {0};
  char e_buffer[512] = {0};
  int f_length = 0;
  int e_length = 0;
  int result_length = 0;
  long double clone_value = value;

  if (precision == 0) {
    precision = 1;  // в g у нас точность = количеству значимые чисел
  }

  int counter_whole = 0;
  // int zero = 0;
  int whole = (long long int)value;
  // if (whole == 0) {
  //   counter_whole++;
  // }
  while (whole != 0) {
    counter_whole++;
    whole /= 10;
  }

  int precision_for_e = precision - 1;
  int precision_for_f = precision - counter_whole;
  int count_numbers_in_whole_part = 0;
  if (precision_for_f < 0) {
    count_numbers_in_whole_part = -precision_for_f;
    precision_for_f = 0;
  }

  int exponent = calculate_exponent(&clone_value);

  f_length = float_to_string(f_buffer, value, precision_for_f, spec);
  e_length = since_notation_string(e_buffer, value, precision_for_e, spec);

  remove_unwanted_zeros(f_buffer,
                        &f_length);  // Удаляем ненужные 0 из обоих форматов
  remove_unwanted_zeros(e_buffer, &e_length);  //
  if (exponent < -4 ||
      exponent >= precision) {  // правило экспоненты (глянул в инете)
    for (int i = 0; i < e_length; i++) {
      *buffer++ = e_buffer[i];
    }
    *buffer = '\0';
    result_length = e_length;
  } else {
    if (e_length <
        f_length) {  // Используем f формат, но если e короче, используем e
      for (int i = 0; i < e_length; i++) {
        buffer[i] = e_buffer[i];
      }
      buffer[e_length] = '\0';
      result_length = e_length;
    } else {
      f_length = (count_numbers_in_whole_part != 0)
                     ? count_numbers_in_whole_part
                     : f_length;
      for (int i = 0; i < f_length; i++) {
        buffer[i] = f_buffer[i];
      }
      buffer[f_length] = '\0';
      result_length = f_length;
    }
  }

  return result_length;
}

int calculate_exponent(long double* value) {  // считает смещения (экспонента)
  int exponent = 0;
  *value = (*value < 0.0) ? -(*value) : *value;

  if (*value != 0.0) {
    if (*value >= 1.0) {
      while (*value >= 10.0) {
        *value /= 10.0;
        exponent++;
        if (exponent > 1000) break;
      }
    } else {
      while (*value < 1.0L && *value != 0.0L) {
        *value *= 10.0;
        exponent--;
        if (*value >= 1.0L) break;
        if (exponent < -1000) break;
      }
    }
  }
  return exponent;
}

void remove_unwanted_zeros(char* buffer, int* length) {
  int dot_pos = -1;  // Находим позицию точки и 'e'/'E' (для научной нотации)
  int e_pos = -1;
  for (int i = 0; i < *length; i++) {
    if (buffer[i] == '.') {
      dot_pos = i;
    }
    if (buffer[i] == 'e' || buffer[i] == 'E') {
      e_pos = i;
      i = *length + 1;  // break
    }
  }

  if (dot_pos != -1) {  // Если точки нет, ничего не делаем

    int end_pos =
        (e_pos != -1)
            ? e_pos - 1
            : *length - 1;  // Если есть 'e'/'E', удаляем только до него

    int new_length = *length;
    for (int i = end_pos; i > dot_pos; i--) {
      if (buffer[i] == '0') {
        delete_char(buffer, i);
        new_length--;
      } else {
        i = dot_pos + 1;
      }
    }

    if (buffer[dot_pos + 1] == '\0' || buffer[dot_pos + 1] == 'e' ||
        buffer[dot_pos + 1] == 'E') {  // Если после точки не осталось цифр
                                       // (только точка), удаляем и точку
      delete_char(buffer, dot_pos);
      new_length--;
    }

    *length = new_length;
    buffer[new_length] = '\0';
  }
}

void delete_char(char* buffer, int position) {
  for (int i = position; buffer[i]; i++) {
    buffer[i] = buffer[i + 1];
  }
}
