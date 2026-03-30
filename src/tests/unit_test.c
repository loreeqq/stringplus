#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"
#include "check.h"

START_TEST(test_s21_strlen) {
  char* s1 = "Hello!";
  char* s2 = "";
  char* s3 = "Test with spaces";

  ck_assert_int_eq(s21_strlen(s1), strlen(s1));
  ck_assert_int_eq(s21_strlen(s2), strlen(s2));
  ck_assert_int_eq(s21_strlen(s3), strlen(s3));
}
END_TEST

START_TEST(test_s21_strchr) {
  char* s1 = "Hello World!";
  char* s2 = "test test test";
  char* s3 = "no match";

  ck_assert_ptr_eq(s21_strchr(s1, 'o'), strchr(s1, 'o'));
  ck_assert_ptr_eq(s21_strchr(s2, 't'), strchr(s2, 't'));
  ck_assert_ptr_eq(s21_strchr(s3, 'x'), strchr(s3, 'x'));
  ck_assert_ptr_eq(s21_strchr(s1, '\0'), strchr(s1, '\0'));
  ck_assert_ptr_eq(s21_strchr("", 'a'), strchr("", 'a'));
  ck_assert_ptr_eq(s21_strchr(s1, 'H'), strchr(s1, 'H'));
}
END_TEST

START_TEST(test_s21_strrchr) {
  char* s1 = "Hello World!";
  char* s2 = "test test test";
  char* s3 = "no match";

  ck_assert_ptr_eq(s21_strrchr(s1, 'o'), strrchr(s1, 'o'));
  ck_assert_ptr_eq(s21_strrchr(s2, 't'), strrchr(s2, 't'));
  ck_assert_ptr_eq(s21_strrchr(s3, 'x'), strrchr(s3, 'x'));
  ck_assert_ptr_eq(s21_strrchr(s1, '\0'), strrchr(s1, '\0'));
}
END_TEST

START_TEST(test_s21_strcspn) {
  char* s1 = "Hello World!";
  char* s2 = "test123";
  char* s3 = "abcdef";

  ck_assert_int_eq(s21_strcspn(s1, "aeiou"), strcspn(s1, "aeiou"));
  ck_assert_int_eq(s21_strcspn(s2, "0123456789"), strcspn(s2, "0123456789"));
  ck_assert_int_eq(s21_strcspn(s3, "xyz"), strcspn(s3, "xyz"));
  ck_assert_int_eq(s21_strcspn(s1, "!"), strcspn(s1, "!"));
  ck_assert_int_eq(s21_strcspn("", "abc"), strcspn("", "abc"));
  ck_assert_int_eq(s21_strcspn(s1, ""), strcspn(s1, ""));
}
END_TEST

START_TEST(test_s21_strpbrk) {
  char* s1 = "Hello World!";
  char* s2 = "Test string";
  char* s3 = "No match";

  ck_assert_ptr_eq(s21_strpbrk(s1, "aeiou"), strpbrk(s1, "aeiou"));
  ck_assert_ptr_eq(s21_strpbrk(s2, "xyz"), strpbrk(s2, "xyz"));
  ck_assert_ptr_eq(s21_strpbrk(s3, "abc"), strpbrk(s3, "abc"));
  ck_assert_ptr_eq(s21_strpbrk(s1, "!"), strpbrk(s1, "!"));
  ck_assert_ptr_eq(s21_strpbrk(s1, ""), strpbrk(s1, ""));
}
END_TEST

START_TEST(test_s21_strstr) {
  char* s1 = "Hello World!";
  char* s2 = "This is a test string for testing";
  char* s3 = "Simple";

  ck_assert_ptr_eq(s21_strstr(s1, "World"), strstr(s1, "World"));
  ck_assert_ptr_eq(s21_strstr(s2, "test"), strstr(s2, "test"));
  ck_assert_ptr_eq(s21_strstr(s3, "ple"), strstr(s3, "ple"));
  ck_assert_ptr_eq(s21_strstr(s1, "XYZ"), strstr(s1, "XYZ"));
  ck_assert_ptr_eq(s21_strstr(s1, ""), strstr(s1, ""));
  ck_assert_ptr_eq(s21_strstr("", "test"), strstr("", "test"));
}
END_TEST

START_TEST(test_s21_strncmp) {
  char* s1 = "Hello World";
  char* s2 = "Hello World";
  char* s3 = "Hello";
  char* s4 = "Hella";
  char* s5 = "Hello World!";

  ck_assert_int_eq(s21_strncmp(s1, s2, 11), strncmp(s1, s2, 11));
  ck_assert_int_eq(s21_strncmp(s1, s2, 11), 0);
  ck_assert_int_eq(s21_strncmp(s1, s3, 5), strncmp(s1, s3, 5));
  ck_assert_int_eq(s21_strncmp(s1, s3, 5), 0);

  int result1 = s21_strncmp(s1, s4, 5);
  int result2 = strncmp(s1, s4, 5);
  ck_assert((result1 > 0 && result2 > 0) || (result1 < 0 && result2 < 0) ||
            (result1 == 0 && result2 == 0));

  ck_assert_int_eq(s21_strncmp(s1, s5, 11), strncmp(s1, s5, 11));
  ck_assert_int_eq(s21_strncmp(s1, s4, 0), strncmp(s1, s4, 0));
  ck_assert_int_eq(s21_strncmp(s1, s4, 0), 0);
  ck_assert_int_eq(s21_strncmp(s3, s4, 10), strncmp(s3, s4, 10));
}
END_TEST

START_TEST(test_s21_strncpy) {
  char dest1[20];
  char dest2[20];
  char* src = "Hello World";

  ck_assert_str_eq(s21_strncpy(dest1, src, 12), strncpy(dest2, src, 12));
  ck_assert_str_eq(dest1, dest2);

  memset(dest1, 0, 20);
  memset(dest2, 0, 20);
  ck_assert_str_eq(s21_strncpy(dest1, src, 5), strncpy(dest2, src, 5));
  dest1[5] = '\0';
  dest2[5] = '\0';
  ck_assert_str_eq(dest1, dest2);

  memset(dest1, 'X', 20);
  memset(dest2, 'X', 20);
  s21_strncpy(dest1, src, 15);
  strncpy(dest2, src, 15);
  ck_assert(memcmp(dest1, dest2, 20) == 0);

  memset(dest1, 'A', 20);
  memset(dest2, 'A', 20);
  s21_strncpy(dest1, src, 0);
  strncpy(dest2, src, 0);
  ck_assert(memcmp(dest1, dest2, 20) == 0);
}
END_TEST

START_TEST(test_s21_strncat) {
  char dest1[30] = "Hello";
  char dest2[30] = "Hello";
  char* src = " World!";

  ck_assert_str_eq(s21_strncat(dest1, src, 8), strncat(dest2, src, 8));
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  ck_assert_str_eq(s21_strncat(dest1, src, 3), strncat(dest2, src, 3));
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  ck_assert_str_eq(s21_strncat(dest1, src, 10), strncat(dest2, src, 10));
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  ck_assert_str_eq(s21_strncat(dest1, src, 0), strncat(dest2, src, 0));
  ck_assert_str_eq(dest1, dest2);

  strcpy(dest1, "Hello");
  strcpy(dest2, "Hello");
  ck_assert_str_eq(s21_strncat(dest1, "", 5), strncat(dest2, "", 5));
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_s21_strtok_basic) {
  char s1[] = "a,b,c";
  char s2[] = "a,b,c";
  char* token1 = strtok(s1, ",");
  char* token2 = s21_strtok(s2, ",");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, ",");
  token2 = s21_strtok(S21_NULL, ",");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, ",");
  token2 = s21_strtok(S21_NULL, ",");
  ck_assert_str_eq(token1, token2);
}
END_TEST

START_TEST(test_s21_strtok_multiple_delims) {
  char s1[] = "a,,b,,c";
  char s2[] = "a,,b,,c";
  char* token1 = strtok(s1, ",");
  char* token2 = s21_strtok(s2, ",");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, ",");
  token2 = s21_strtok(S21_NULL, ",");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, ",");
  token2 = s21_strtok(S21_NULL, ",");
  ck_assert_str_eq(token1, token2);
}
END_TEST

START_TEST(test_s21_strtok_empty_string) {
  char s1[] = "";
  char s2[] = "";
  char* token1 = strtok(s1, ",");
  char* token2 = s21_strtok(s2, ",");
  ck_assert_ptr_eq(token1, token2);
  ck_assert_ptr_eq(token1, S21_NULL);
}
END_TEST

START_TEST(test_s21_strtok_only_delims) {
  char s1[] = ",,,";
  char s2[] = ",,,";
  char* token1 = strtok(s1, ",");
  char* token2 = s21_strtok(s2, ",");
  ck_assert_ptr_eq(token1, token2);
  ck_assert_ptr_eq(token1, S21_NULL);
}
END_TEST

START_TEST(test_s21_strtok_multiple_delimiters) {
  char s1[] = "hello   world\t test";
  char s2[] = "hello   world\t test";
  char* token1 = strtok(s1, " \t");
  char* token2 = s21_strtok(s2, " \t");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, " \t");
  token2 = s21_strtok(S21_NULL, " \t");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, " \t");
  token2 = s21_strtok(S21_NULL, " \t");
  ck_assert_str_eq(token1, token2);
}
END_TEST

START_TEST(test_s21_strtok_delims_at_start_end) {
  char s1[] = ",,a,,b,c,,";
  char s2[] = ",,a,,b,c,,";
  char* token1 = strtok(s1, ",");
  char* token2 = s21_strtok(s2, ",");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, ",");
  token2 = s21_strtok(S21_NULL, ",");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, ",");
  token2 = s21_strtok(S21_NULL, ",");
  ck_assert_str_eq(token1, token2);

  token1 = strtok(NULL, ",");
  token2 = s21_strtok(S21_NULL, ",");
  ck_assert_ptr_eq(token1, token2);
}
END_TEST

START_TEST(test_s21_strerror) {
  for (int i = 0; i < 10; i++) {
    ck_assert_str_eq(s21_strerror(i), strerror(i));
  }

  ck_assert_str_eq(s21_strerror(ENOENT), strerror(ENOENT));
  ck_assert_str_eq(s21_strerror(EACCES), strerror(EACCES));
  ck_assert_str_eq(s21_strerror(EINVAL), strerror(EINVAL));
}
END_TEST

START_TEST(test_s21_memchr_basic) {
  char* s1 = "Hello! How are U";
  ck_assert_ptr_eq(s21_memchr(s1, 'o', 6), memchr(s1, 'o', 6));
}
END_TEST

START_TEST(test_s21_memchr_not_found) {
  char* s1 = "Hello! How are U";
  ck_assert_ptr_eq(s21_memchr(s1, 'z', 6), memchr(s1, 'z', 6));
  ck_assert_ptr_eq(s21_memchr(s1, 'z', 6), S21_NULL);
}
END_TEST

START_TEST(test_s21_memchr_first_char) {
  char* s1 = "Hello!";
  ck_assert_ptr_eq(s21_memchr(s1, 'H', 6), memchr(s1, 'H', 6));
  ck_assert_ptr_eq(s21_memchr(s1, 'H', 6), s1);
}
END_TEST

START_TEST(test_s21_memchr_zero_size) {
  char* s1 = "Hello!";
  ck_assert_ptr_eq(s21_memchr(s1, 'H', 0), memchr(s1, 'H', 0));
  ck_assert_ptr_eq(s21_memchr(s1, 'H', 0), S21_NULL);
}
END_TEST

START_TEST(test_s21_memchr_null_byte) {
  char s1[] = "Hello\0World";
  ck_assert_ptr_eq(s21_memchr(s1, '\0', 11), memchr(s1, '\0', 11));
}
END_TEST

START_TEST(test_s21_memchr_beyond_string) {
  char* s1 = "Hello";
  ck_assert_ptr_eq(s21_memchr(s1, 'o', 10), memchr(s1, 'o', 10));
}
END_TEST

START_TEST(test_s21_memcmp_equal) {
  char* s1 = "Hello!";
  char* s2 = "Hello!";
  ck_assert_int_eq(s21_memcmp(s1, s2, 4), memcmp(s1, s2, 4));
  ck_assert_int_eq(s21_memcmp(s1, s2, 4), 0);
}
END_TEST

START_TEST(test_s21_memcmp_different) {
  char* s1 = "Hello!";
  char* s3 = "test";
  ck_assert_int_eq(s21_memcmp(s1, s3, 4), memcmp(s1, s3, 4));
}
END_TEST

START_TEST(test_s21_memcmp_first_greater) {
  char* s1 = "Hello";
  char* s2 = "Hallo";
  int result1 = s21_memcmp(s1, s2, 5);
  int result2 = memcmp(s1, s2, 5);
  ck_assert((result1 > 0 && result2 > 0) || (result1 < 0 && result2 < 0) ||
            (result1 == 0 && result2 == 0));
}
END_TEST

START_TEST(test_s21_memcmp_zero_size) {
  char* s1 = "Hello";
  char* s2 = "World";
  ck_assert_int_eq(s21_memcmp(s1, s2, 0), memcmp(s1, s2, 0));
  ck_assert_int_eq(s21_memcmp(s1, s2, 0), 0);
}
END_TEST

START_TEST(test_s21_memcmp_partial) {
  char* s1 = "Hello";
  char* s2 = "Help";
  ck_assert_int_eq(s21_memcmp(s1, s2, 3), memcmp(s1, s2, 3));
  ck_assert_int_eq(s21_memcmp(s1, s2, 3), 0);
}
END_TEST

START_TEST(test_s21_memcmp_with_null_bytes) {
  char s1[] = "Hello\0World";
  char s2[] = "Hello\0Test";
  ck_assert_int_eq(s21_memcmp(s1, s2, 11), memcmp(s1, s2, 11));
}
END_TEST

START_TEST(test_s21_memcpy_basic) {
  char src[] = "Hello, World!";
  char dest1[20] = {0};
  char dest2[20] = {0};

  s21_memcpy(dest1, src, 13);
  memcpy(dest2, src, 13);
  ck_assert_int_eq(memcmp(dest1, dest2, 13), 0);
}
END_TEST

START_TEST(test_s21_memcpy_partial) {
  char src[] = "Hello, World!";
  char dest1[20] = {0};
  char dest2[20] = {0};

  s21_memcpy(dest1, src, 5);
  memcpy(dest2, src, 5);
  ck_assert_int_eq(memcmp(dest1, dest2, 5), 0);
}
END_TEST

START_TEST(test_s21_memcpy_zero_size) {
  char src[] = "Hello";
  char dest1[10] = "Test";
  char dest2[10] = "Test";

  s21_memcpy(dest1, src, 0);
  memcpy(dest2, src, 0);
  ck_assert_int_eq(memcmp(dest1, dest2, 10), 0);
}
END_TEST

START_TEST(test_s21_memcpy_return_value) {
  char src[] = "Hello";
  char dest[10];

  void* result1 = s21_memcpy(dest, src, 5);
  void* result2 = memcpy(dest, src, 5);
  ck_assert_ptr_eq(result1, dest);
  ck_assert_ptr_eq(result2, dest);
}
END_TEST

START_TEST(test_s21_memcpy_with_null_bytes) {
  char src[] = "Hello\0World";
  char dest1[15] = {0};
  char dest2[15] = {0};

  s21_memcpy(dest1, src, 11);
  memcpy(dest2, src, 11);
  ck_assert_int_eq(memcmp(dest1, dest2, 11), 0);
}
END_TEST

START_TEST(test_s21_memcpy_single_char) {
  char src = 'A';
  char dest1, dest2;

  s21_memcpy(&dest1, &src, 1);
  memcpy(&dest2, &src, 1);
  ck_assert_int_eq(dest1, dest2);
  ck_assert_int_eq(dest1, 'A');
}
END_TEST

START_TEST(test_s21_memset_basic) {
  char str1[20] = "Hello, World!";
  char str2[20] = "Hello, World!";

  s21_memset(str1, 'X', 5);
  memset(str2, 'X', 5);
  ck_assert_int_eq(memcmp(str1, str2, 20), 0);
}
END_TEST

START_TEST(test_s21_memset_zero) {
  char str1[20] = "Hello, World!";
  char str2[20] = "Hello, World!";

  s21_memset(str1, 0, 5);
  memset(str2, 0, 5);
  ck_assert_int_eq(memcmp(str1, str2, 20), 0);
}
END_TEST

START_TEST(test_s21_memset_zero_size) {
  char str1[20] = "Hello, World!";
  char str2[20] = "Hello, World!";

  s21_memset(str1, 'X', 0);
  memset(str2, 'X', (0));
  ck_assert_int_eq(memcmp(str1, str2, 20), 0);
}
END_TEST

START_TEST(test_s21_memset_return_value) {
  char str[20] = "Hello";

  void* result1 = s21_memset(str, 'X', 5);
  void* result2 = memset(str, 'X', 5);
  ck_assert_ptr_eq(result1, str);
  ck_assert_ptr_eq(result2, str);
}
END_TEST

START_TEST(test_s21_memset_full_string) {
  char str1[10] = "Hello";
  char str2[10] = "Hello";

  s21_memset(str1, 'A', 10);
  memset(str2, 'A', 10);
  ck_assert_int_eq(memcmp(str1, str2, 10), 0);
}
END_TEST

START_TEST(test_s21_memset_int_value) {
  int arr1[5] = {1, 2, 3, 4, 5};
  int arr2[5] = {1, 2, 3, 4, 5};

  s21_memset(arr1, 0, sizeof(arr1));
  memset(arr2, 0, sizeof(arr2));
  ck_assert_int_eq(memcmp(arr1, arr2, sizeof(arr1)), 0);
}
END_TEST

START_TEST(test_s21_memset_negative_char) {
  char str1[10] = "Hello";
  char str2[10] = "Hello";

  s21_memset(str1, -1, 5);
  memset(str2, -1, 5);
  ck_assert_int_eq(memcmp(str1, str2, 10), 0);
}
END_TEST

START_TEST(test_s21_to_upper_basic) {
  const char* src = "Hello, World! 123";
  char* res = (char*)s21_to_upper(src);
  ck_assert_str_eq(res, "HELLO, WORLD! 123");
  free(res);
}
END_TEST

START_TEST(test_s21_to_upper_mixed) {
  const char* src = "aBcDeFzZ";
  char* res = (char*)s21_to_upper(src);
  ck_assert_str_eq(res, "ABCDEFZZ");
  free(res);
}
END_TEST

START_TEST(test_s21_to_upper_empty_and_no_changes) {
  const char* src1 = "";
  const char* src2 = "1234!?";
  char* res1 = (char*)s21_to_upper(src1);
  char* res2 = (char*)s21_to_upper(src2);
  ck_assert_str_eq(res1, "");
  ck_assert_str_eq(res2, "1234!?");
  free(res1);
  free(res2);
}
END_TEST

START_TEST(test_s21_to_lower_basic) {
  const char* src = "HeLLo, WoRLD! 123";
  char* res = (char*)s21_to_lower(src);
  ck_assert_str_eq(res, "hello, world! 123");
  free(res);
}
END_TEST

START_TEST(test_s21_to_lower_mixed) {
  const char* src = "AbCdEfZz";
  char* res = (char*)s21_to_lower(src);
  ck_assert_str_eq(res, "abcdefzz");
  free(res);
}
END_TEST

START_TEST(test_s21_to_lower_empty_and_no_changes) {
  const char* src1 = "";
  const char* src2 = "1234!?";
  char* res1 = (char*)s21_to_lower(src1);
  char* res2 = (char*)s21_to_lower(src2);
  ck_assert_str_eq(res1, "");
  ck_assert_str_eq(res2, "1234!?");
  free(res1);
  free(res2);
}
END_TEST

START_TEST(test_s21_trim_spaces) {
  const char* src = "   hello world   ";
  const char* trim_chars = " ";
  char* res = (char*)s21_trim(src, trim_chars);
  ck_assert_str_eq(res, "hello world");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_multiple_chars) {
  const char* src = "\t\n--test-string--\n";
  const char* trim_chars = "\t\n-";
  char* res = (char*)s21_trim(src, trim_chars);
  ck_assert_str_eq(res, "test-string");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_no_trim_chars_present) {
  const char* src = "abc";
  const char* trim_chars = "xyz";
  char* res = (char*)s21_trim(src, trim_chars);
  ck_assert_str_eq(res, "abc");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_all_chars_trimmed) {
  const char* src = "xxx";
  const char* trim_chars = "x";
  char* res = (char*)s21_trim(src, trim_chars);
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_empty_trim_set) {
  const char* src = "  test  ";
  const char* trim_chars = "";
  char* res = (char*)s21_trim(src, trim_chars);
  ck_assert_str_eq(res, "  test  ");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_middle) {
  const char* src = "HelloWorld";
  const char* str = " ";
  s21_size index = 5;
  char* res = (char*)s21_insert(src, str, index);
  ck_assert_str_eq(res, "Hello World");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_at_start) {
  const char* src = "world";
  const char* str = "Hello ";
  s21_size index = 0;
  char* res = (char*)s21_insert(src, str, index);
  ck_assert_str_eq(res, "Hello world");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_at_end) {
  const char* src = "Hello";
  const char* str = " world";
  s21_size index = 5;
  char* res = (char*)s21_insert(src, str, index);
  ck_assert_str_eq(res, "Hello world");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_empty_src) {
  const char* src = "";
  const char* str = "data";
  s21_size index = 0;
  char* res = (char*)s21_insert(src, str, index);
  ck_assert_str_eq(res, "data");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_empty_str) {
  const char* src = "Hello";
  const char* str = "";
  s21_size index = 3;
  char* res = (char*)s21_insert(src, str, index);
  ck_assert_str_eq(res, "Hello");
  free(res);
}
END_TEST

START_TEST(test_s21_sprintf_simple_literal) {
  char buf_s21[128] = {0};
  char buf_std[128] = {0};

  int r1 = s21_sprintf(buf_s21, "Simple literal string");
  int r2 = sprintf(buf_std, "Simple literal string");

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_null_destination) {
  char buf_std1[128] = {0};
  int r1 = s21_sprintf(buf_std1, "Num: %d, Str: %s", 42, "test");
  char buf_std2[128] = {0};
  int r2 = sprintf(buf_std2, "Num: %d, Str: %s", 42, "test");

  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_s21_sprintf_integers_basic) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  int r1 = s21_sprintf(buf_s21, "d:%d i:%i u:%u", -123, 456, 3000000000u);
  int r2 = sprintf(buf_std, "d:%d i:%i u:%u", -123, 456, 3000000000u);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_integers_with_flags_width_precision) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  int r1 = s21_sprintf(buf_s21, "%+08d % 6i %.5u", -42, 42, 13u);
  int r2 = sprintf(buf_std, "%+08d % 6i %.5u", -42, 42, 13u);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_octal_hex) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  int r1 = s21_sprintf(buf_s21, "%#o %#x %#X", 0755, 0x1af, 0x1af);
  int r2 = sprintf(buf_std, "%#o %#x %#X", 0755, 0x1af, 0x1af);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_char_and_string) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  int r1 =
      s21_sprintf(buf_s21, "c:%c %-5c s:%s %.3s", 'A', 'B', "string", "string");
  int r2 =
      sprintf(buf_std, "c:%c %-5c s:%s %.3s", 'A', 'B', "string", "string");

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_mixed_specifiers) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  int r1 = s21_sprintf(buf_s21, "int:%-6d hex:%#x str:%10s", -100, 255, "abc");
  int r2 = sprintf(buf_std, "int:%-6d hex:%#x str:%10s", -100, 255, "abc");

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_floats_basic) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  int r1 = s21_sprintf(buf_s21, "%f %.2f %+8.3f", 0.0, 123.456, -3.14159);
  int r2 = sprintf(buf_std, "%f %.2f %+8.3f", 0.0, 123.456, -3.14159);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_floats_scientific) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  double small = 1;
  double big = 1;

  int r1 = s21_sprintf(buf_s21, "%e %E", small, big);
  int r2 = sprintf(buf_std, "%e %E", small, big);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_floats_g_specifier) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  double v1 = 0.1234;
  double v2 = 12345.6789;

  int r1 = s21_sprintf(buf_s21, "%.1g %.1g", v1, v2);
  int r2 = sprintf(buf_std, "%.1g %.1g", v1, v2);
  printf("\n%d --- %d\n%s --- %s\n", r1, r2, buf_s21, buf_std);
  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_percent_and_pointer) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  int value = 42;

  int r1 = s21_sprintf(buf_s21, "ptr=%p 100%% done", (void*)&value);
  int r2 = sprintf(buf_std, "ptr=%p 100%% done", (void*)&value);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_length_modifiers) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  short hs = -123;
  long lg = 1234567890L;
  long long llg = -922337203685477580LL;

  int r1 = s21_sprintf(buf_s21, "%hd %ld %lld", hs, lg, llg);
  int r2 = sprintf(buf_std, "%hd %ld %lld", hs, lg, llg);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

START_TEST(test_s21_sprintf_float_lengths) {
  char buf_s21[256] = {0};
  char buf_std[256] = {0};

  double d = 3.1415926535;
  long double ld = 2.718281828459045L;

  int r1 = s21_sprintf(buf_s21, "%lf %Lf", d, ld);
  int r2 = sprintf(buf_std, "%lf %Lf", d, ld);

  ck_assert_int_eq(r1, r2);
  ck_assert_str_eq(buf_s21, buf_std);
}
END_TEST

Suite* s21_strlen_suite(void) {
  Suite* s = suite_create("s21_strlen");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strlen);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strchr_suite(void) {
  Suite* s = suite_create("s21_strchr");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strchr);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strrchr_suite(void) {
  Suite* s = suite_create("s21_strrchr");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strrchr);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strcspn_suite(void) {
  Suite* s = suite_create("s21_strcspn");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strcspn);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strpbrk_suite(void) {
  Suite* s = suite_create("s21_strpbrk");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strpbrk);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strstr_suite(void) {
  Suite* s = suite_create("s21_strstr");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strstr);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strncmp_suite(void) {
  Suite* s = suite_create("s21_strncmp");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strncmp);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strncpy_suite(void) {
  Suite* s = suite_create("s21_strncpy");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strncpy);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strncat_suite(void) {
  Suite* s = suite_create("s21_strncat");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strncat);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strtok_suite(void) {
  Suite* s = suite_create("s21_strtok");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strtok_basic);
  tcase_add_test(tc, test_s21_strtok_multiple_delims);
  tcase_add_test(tc, test_s21_strtok_empty_string);
  tcase_add_test(tc, test_s21_strtok_only_delims);
  tcase_add_test(tc, test_s21_strtok_multiple_delimiters);
  tcase_add_test(tc, test_s21_strtok_delims_at_start_end);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_strerror_suite(void) {
  Suite* s = suite_create("s21_strerror");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strerror);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_memchr_suite(void) {
  Suite* s = suite_create("s21_memchr");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_memchr_basic);
  tcase_add_test(tc, test_s21_memchr_not_found);
  tcase_add_test(tc, test_s21_memchr_first_char);
  tcase_add_test(tc, test_s21_memchr_zero_size);
  tcase_add_test(tc, test_s21_memchr_null_byte);
  tcase_add_test(tc, test_s21_memchr_beyond_string);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_memcmp_suite(void) {
  Suite* s = suite_create("s21_memcmp");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_memcmp_equal);
  tcase_add_test(tc, test_s21_memcmp_different);
  tcase_add_test(tc, test_s21_memcmp_first_greater);
  tcase_add_test(tc, test_s21_memcmp_zero_size);
  tcase_add_test(tc, test_s21_memcmp_partial);
  tcase_add_test(tc, test_s21_memcmp_with_null_bytes);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_memcpy_suite(void) {
  Suite* s = suite_create("s21_memcpy");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_memcpy_basic);
  tcase_add_test(tc, test_s21_memcpy_partial);
  tcase_add_test(tc, test_s21_memcpy_zero_size);
  tcase_add_test(tc, test_s21_memcpy_return_value);
  tcase_add_test(tc, test_s21_memcpy_with_null_bytes);
  tcase_add_test(tc, test_s21_memcpy_single_char);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_memset_suite(void) {
  Suite* s = suite_create("s21_memset");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_memset_basic);
  tcase_add_test(tc, test_s21_memset_zero);
  tcase_add_test(tc, test_s21_memset_zero_size);
  tcase_add_test(tc, test_s21_memset_return_value);
  tcase_add_test(tc, test_s21_memset_full_string);
  tcase_add_test(tc, test_s21_memset_int_value);
  tcase_add_test(tc, test_s21_memset_negative_char);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_to_upper_suite(void) {
  Suite* s = suite_create("s21_to_upper");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_to_upper_basic);
  tcase_add_test(tc, test_s21_to_upper_mixed);
  tcase_add_test(tc, test_s21_to_upper_empty_and_no_changes);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_to_lower_suite(void) {
  Suite* s = suite_create("s21_to_lower");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_to_lower_basic);
  tcase_add_test(tc, test_s21_to_lower_mixed);
  tcase_add_test(tc, test_s21_to_lower_empty_and_no_changes);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_trim_suite(void) {
  Suite* s = suite_create("s21_trim");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_trim_spaces);
  tcase_add_test(tc, test_s21_trim_multiple_chars);
  tcase_add_test(tc, test_s21_trim_no_trim_chars_present);
  tcase_add_test(tc, test_s21_trim_all_chars_trimmed);
  tcase_add_test(tc, test_s21_trim_empty_trim_set);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_insert_suite(void) {
  Suite* s = suite_create("s21_insert");
  TCase* tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_insert_middle);
  tcase_add_test(tc, test_s21_insert_at_start);
  tcase_add_test(tc, test_s21_insert_at_end);
  tcase_add_test(tc, test_s21_insert_empty_src);
  tcase_add_test(tc, test_s21_insert_empty_str);
  suite_add_tcase(s, tc);
  return s;
}

Suite* s21_sprintf_suite(void) {
  Suite* s = suite_create("s21_sprintf");
  TCase* tc = tcase_create("Core");

  tcase_add_test(tc, test_s21_sprintf_simple_literal);
  tcase_add_test(tc, test_s21_sprintf_null_destination);
  tcase_add_test(tc, test_s21_sprintf_integers_basic);
  tcase_add_test(tc, test_s21_sprintf_integers_with_flags_width_precision);
  tcase_add_test(tc, test_s21_sprintf_octal_hex);
  tcase_add_test(tc, test_s21_sprintf_char_and_string);
  tcase_add_test(tc, test_s21_sprintf_mixed_specifiers);
  tcase_add_test(tc, test_s21_sprintf_floats_basic);
  tcase_add_test(tc, test_s21_sprintf_floats_scientific);
  tcase_add_test(tc, test_s21_sprintf_floats_g_specifier);
  tcase_add_test(tc, test_s21_sprintf_percent_and_pointer);
  tcase_add_test(tc, test_s21_sprintf_length_modifiers);
  tcase_add_test(tc, test_s21_sprintf_float_lengths);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  SRunner* sr = srunner_create(NULL);

  srunner_add_suite(sr, s21_strlen_suite());
  srunner_add_suite(sr, s21_strchr_suite());
  srunner_add_suite(sr, s21_strrchr_suite());
  srunner_add_suite(sr, s21_strcspn_suite());
  srunner_add_suite(sr, s21_strpbrk_suite());
  srunner_add_suite(sr, s21_strstr_suite());
  srunner_add_suite(sr, s21_strncmp_suite());
  srunner_add_suite(sr, s21_strncpy_suite());
  srunner_add_suite(sr, s21_strncat_suite());
  srunner_add_suite(sr, s21_strtok_suite());
  srunner_add_suite(sr, s21_strerror_suite());

  srunner_add_suite(sr, s21_memchr_suite());
  srunner_add_suite(sr, s21_memcmp_suite());
  srunner_add_suite(sr, s21_memcpy_suite());
  srunner_add_suite(sr, s21_memset_suite());

  srunner_add_suite(sr, s21_to_upper_suite());
  srunner_add_suite(sr, s21_to_lower_suite());
  srunner_add_suite(sr, s21_trim_suite());
  srunner_add_suite(sr, s21_insert_suite());

  srunner_add_suite(sr, s21_sprintf_suite());

  srunner_run_all(sr, CK_VERBOSE);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
