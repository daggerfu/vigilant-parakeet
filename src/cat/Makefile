CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

all: s21_cat

s21_cat: s21_cat.c s21_cat.h
	$(CC) $(CFLAGS) -o s21_cat s21_cat.c

clean:
	rm -f s21_cat

test: s21_cat
	@echo "Testing s21_cat..."
	@echo "Test 1: Basic cat"
	@echo "hello" > test.txt
	@./s21_cat test.txt
	@rm -f test.txt
	@echo "Test passed!"

.PHONY: all clean test
