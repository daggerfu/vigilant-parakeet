#include "s21_cat.h"

void parse_cat_flags(int argc, char *argv[], CatFlags *flags, int *file_start) {
    // Initialize flags to false
    flags->number_nonblank = false;
    flags->show_ends = false;
    flags->number_all = false;
    flags->squeeze_blank = false;
    flags->show_tabs = false;
    
    *file_start = 1; // Default: start from argv[1]
    
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            // Process flags
            for (int j = 1; argv[i][j] != '\0'; j++) {
                switch (argv[i][j]) {
                    case 'b':
                        flags->number_nonblank = true;
                        break;
                    case 'e':
                        flags->show_ends = true;
                        break;
                    case 'E':
                        flags->show_ends = true;
                        break;
                    case 'n':
                        flags->number_all = true;
                        break;
                    case 's':
                        flags->squeeze_blank = true;
                        break;
                    case 't':
                        flags->show_tabs = true;
                        break;
                    case 'T':
                        flags->show_tabs = true;
                        break;
                    default:
                        fprintf(stderr, "s21_cat: invalid option -- '%c'\n", argv[i][j]);
                        exit(1);
                }
            }
            *file_start = i + 1;
        } else {
            // First non-flag argument
            *file_start = i;
            break;
        }
    }
}

void process_file(const char *filename, CatFlags flags) {
    FILE *file;
    
    if (strcmp(filename, "-") == 0) {
        file = stdin;
    } else {
        file = fopen(filename, "r");
        if (file == NULL) {
            fprintf(stderr, "s21_cat: %s: No such file or directory\n", filename);
            return;
        }
    }
    
    int ch;
    int line_num = 1;
    bool at_line_start = true;
    bool prev_blank = false;
    
    while ((ch = fgetc(file)) != EOF) {
        // Handle squeeze blank lines (-s flag)
        if (flags.squeeze_blank) {
            if (ch == '\n' && prev_blank) {
                continue;
            }
        }
        
        // Check if we need to print line number
        if (at_line_start) {
            bool should_number = false;
            if (flags.number_all) {
                should_number = true;
            } else if (flags.number_nonblank && ch != '\n') {
                should_number = true;
            }
            
            if (should_number) {
                printf("%6d\t", line_num++);
            }
        }
        
        // Print character or its representation
        if (ch == '\t' && flags.show_tabs) {
            printf("^I");
        } else if (ch == '\n') {
            if (flags.show_ends) {
                printf("$\n");
            } else {
                putchar(ch);
            }
            at_line_start = true;
            prev_blank = true;
            continue;
        } else {
            putchar(ch);
        }
        
        at_line_start = false;
        prev_blank = (ch == '\n');
    }
    
    if (file != stdin) {
        fclose(file);
    }
}

int main(int argc, char *argv[]) {
    CatFlags flags;
    int file_start;
    
    parse_cat_flags(argc, argv, &flags, &file_start);
    
    // If no files specified, read from stdin
    if (file_start >= argc) {
        process_file("-", flags);
    } else {
        for (int i = file_start; i < argc; i++) {
            process_file(argv[i], flags);
        }
    }
    
    return 0;
}
