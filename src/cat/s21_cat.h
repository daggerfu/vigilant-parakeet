#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Flags structure for cat
typedef struct {
    bool number_nonblank;  // -b
    bool show_ends;        // -e, -E
    bool number_all;       // -n
    bool squeeze_blank;    // -s
    bool show_tabs;        // -t, -T
} CatFlags;

// Function declarations
void parse_cat_flags(int argc, char *argv[], CatFlags *flags, int *file_start);
void process_file(const char *filename, CatFlags flags);
void cat_with_flags(FILE *file, CatFlags flags);

#endif // S21_CAT_H
