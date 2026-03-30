.PHONY: all clean rebuild test s21_string.a gcov_report

FLAGS = -Wall -Wextra -Werror
CC = gcc
S21_STRING = s21_stringplus/*.c
S21_STRING_CS = string_cs/*
S21_STRINGO = s21_*.o
S21_SPRINTF = s21_sprintf/integer_nums/*.c s21_sprintf/*.c
FLAGS_TEST = -lcheck -lm -lpthread
PATH_CHECK = -I/opt/homebrew/include -L/opt/homebrew/lib
PATH_GCOV_DATA = gcov_data/

all: s21_string.a test gcov_report

clean:
	rm -f *.o *.out test *.a 
	rm -rf $(PATH_GCOV_DATA)/*

rebuild: clean all

test: s21_string.a
	$(CC) $(PATH_CHECK) $(FLAGS_TEST) $(FLAGS) $(S21_STRING) $(S21_STRING_CS) $(S21_SPRINTF) -L. s21_string.a tests/unit_test.c -o test

s21_string.a:
	$(CC) -c $(FLAGS) $(S21_STRING) $(S21_STRING_CS) $(S21_SPRINTF)
	ar rcs s21_string.a $(S21_STRINGO)
	ranlib s21_string.a

gcov_report: s21_string.a
	mkdir gcov_data
	$(CC) $(FLAGS) --coverage tests/unit_test.c $(S21_STRING) $(S21_STRING_CS) $(S21_SPRINTF) $(FLAGS_TEST) $(PATH_CHECK) -L. s21_string.a -o $(PATH_GCOV_DATA)gcov_string
	$(PATH_GCOV_DATA)gcov_string
	lcov -t "report" -c -d $(PATH_GCOV_DATA) --output-file $(PATH_GCOV_DATA)coverage.info
	genhtml $(PATH_GCOV_DATA)coverage.info --output-directory $(PATH_GCOV_DATA)report/
	open $(PATH_GCOV_DATA)report/index.html
