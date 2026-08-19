#ifndef S21_GREP_H
#define S21_GREP_H

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <regex.h>

// Flags structure for grep
typedef struct {
    bool pattern_flag;     // -e
    bool ignore_case;      // -i
    bool invert_match;     // -v
    bool count_only;       // -c
    bool files_only;       // -l
    bool line_number;      // -n
    bool no_filename;      // -h
    bool silent;           // -s
    bool only_matching;    // -o
    char **patterns;       // Array of patterns from -e and -f
    int pattern_count;     // Number of patterns
} GrepFlags;

// Function declarations
void parse_grep_flags(int argc, char *argv[], GrepFlags *flags, int *pattern_start, int *file_start);
void process_grep_file(const char *filename, GrepFlags *flags, regex_t *compiled_patterns, int num_patterns, bool print_filename);
int compile_patterns(GrepFlags *flags, regex_t **compiled_patterns);
void free_patterns(regex_t *compiled_patterns, int count);

#endif // S21_GREP_H
