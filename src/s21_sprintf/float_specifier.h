#ifndef FLOAT_SPECIFIER
#define FLOAT_SPECIFIER
#include <stdarg.h>

#include "s21_sprintf.h"
#define S21_EPSILON 1e-10
#define S21_INF 1.0f / 0.0f  // бесконечность

char* s21_float_specifier(
    char* ptr_format, Specs_sprintf* spec, va_list* args, char** ptr_str,
    int* written_count);  // парсинг спецификатора на наличие float
long double s21_check_specifier(Specs_sprintf* spec,
                                va_list* args);  // проверка спецификатора
int float_to_string(char* ptr_buffer, long double value, int precision,
                    Specs_sprintf* spec);  // f F lf Lf в char*
void s21_rouding_float(long long int* whole_part, long long int* decimal_part,
                       int precision, long double float_decimal_part,
                       int* count_zero);  // округление
char* to_string(char* ptr_buffer, int value,
                int* legth);                 // форматирование числа в строку
void reverse_string(char* str, int length);  // переворот строки
int detected_inf_nan(char* ptr_buffer, Specs_sprintf* spec,
                     long double value);  // есть ли инфинити или нан
char* string_decimal_part(
    char* ptr_buffer, int decimal_part, int* length,
    int count_zero);  // чтобы не было повторений, превращение десятичной части
                      // в строку
char* string_notation(
    char* ptr_buffer, int* length, int count_displacement,
    int sign_displacement,
    Specs_sprintf* spec);  // для вывода научной нотации (е+01)
int since_notation_string(char* buffer, long double value, int precision,
                          Specs_sprintf* spec);  // научная нотация в строку
int counter_zero(long double val,
                 int precision);  // считает сколько нулей перед десятичным
                                  // числом (0005 = 3 нуля перед 5)
int shortest_path_g_spec(char* buffer, long double value, int precision,
                         Specs_sprintf* spec);  // спецификатор g/G
int calculate_exponent(long double* value);     // считает смещения (экспонента)
void remove_unwanted_zeros(char* buffer, int* length);  // удаляет лишние нули
void delete_char(char* buffer, int position);  // удаляет символ из массива

#endif  // FLOAT_SPECIFIER
