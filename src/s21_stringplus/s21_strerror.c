#include "s21_strerror.h"

#include "../s21_string.h"
#include "stdio.h"

char* s21_strerror(int errnum) {
  char* result = S21_NULL;

  if (errnum < 0 || errnum >= S21_NUMBER_OF_ERRORS) {
    static char unknown_error[50];

#ifdef __APPLE__
    sprintf(unknown_error, "Unknown error: %d", errnum);
#elif __linux__
    sprintf(unknown_error, "Unknown error %d", errnum);
#elif _WIN32
    sprintf(unknown_error, "Unknown Windows error: %d", errnum);
#else
    sprintf(unknown_error, "Unknown system error: %d", errnum);
#endif

    result = unknown_error;
  } else {
    result = (char*)s21_error_array[errnum];
  }

  return result;
}
