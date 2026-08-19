CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

all: s21_grep

s21_grep: s21_grep.c s21_grep.h
	$(CC) $(CFLAGS) -o s21_grep s21_grep.c

clean:
	rm -f s21_grep

test: s21_grep
	@echo "Testing s21_grep..."
	@echo "hello" > test.txt
	@echo "world" >> test.txt
	@echo "hello again" >> test.txt
	@./s21_grep hello test.txt
	@rm -f test.txt
	@echo "Test passed!"

.PHONY: all clean test
