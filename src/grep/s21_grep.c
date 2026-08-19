#include "s21_grep.h"

#define _GNU_SOURCE

void parse_grep_flags(int argc, char *argv[], GrepFlags *flags, int *pattern_start, int *file_start) {
    // Initialize flags to false
    flags->pattern_flag = false;
    flags->ignore_case = false;
    flags->invert_match = false;
    flags->count_only = false;
    flags->files_only = false;
    flags->line_number = false;
    flags->no_filename = false;
    flags->silent = false;
    flags->only_matching = false;
    flags->patterns = NULL;
    flags->pattern_count = 0;
    
    *pattern_start = -1;
    *file_start = -1;
    
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            // Process flags
            for (int j = 1; argv[i][j] != '\0'; j++) {
                switch (argv[i][j]) {
                    case 'e':
                        flags->pattern_flag = true;
                        if (i + 1 < argc) {
                            flags->pattern_count++;
                            flags->patterns = realloc(flags->patterns, flags->pattern_count * sizeof(char*));
                            flags->patterns[flags->pattern_count - 1] = strdup(argv[++i]);
                        }
                        goto next_arg;
                    case 'i':
                        flags->ignore_case = true;
                        break;
                    case 'v':
                        flags->invert_match = true;
                        break;
                    case 'c':
                        flags->count_only = true;
                        break;
                    case 'l':
                        flags->files_only = true;
                        break;
                    case 'n':
                        flags->line_number = true;
                        break;
                    case 'h':
                        flags->no_filename = true;
                        break;
                    case 's':
                        flags->silent = true;
                        break;
                    case 'f':
                        if (i + 1 < argc) {
                            FILE *file = fopen(argv[++i], "r");
                            if (file) {
                                char *line = NULL;
                                size_t len = 0;
                                while (getline(&line, &len, file) != -1) {
                                    // Remove newline
                                    line[strcspn(line, "\n")] = 0;
                                    if (strlen(line) > 0) {
                                        flags->pattern_count++;
                                        flags->patterns = realloc(flags->patterns, flags->pattern_count * sizeof(char*));
                                        flags->patterns[flags->pattern_count - 1] = strdup(line);
                                    }
                                }
                                free(line);
                                fclose(file);
                            }
                        }
                        goto next_arg;
                    case 'o':
                        flags->only_matching = true;
                        break;
                    default:
                        fprintf(stderr, "s21_grep: invalid option -- '%c'\n", argv[i][j]);
                        exit(1);
                }
            }
            next_arg:;
        } else {
            // First non-flag argument is the pattern (if no -e was used)
            if (*pattern_start == -1 && !flags->pattern_flag) {
                *pattern_start = i;
                flags->pattern_count = 1;
                flags->patterns = malloc(sizeof(char*));
                flags->patterns[0] = argv[i];
            } else if (*file_start == -1) {
                *file_start = i;
            }
        }
    }
}

int compile_patterns(GrepFlags *flags, regex_t **compiled_patterns) {
    int cflags = REG_EXTENDED | REG_NOSUB;
    if (flags->ignore_case) {
        cflags |= REG_ICASE;
    }
    
    *compiled_patterns = malloc(flags->pattern_count * sizeof(regex_t));
    
    for (int i = 0; i < flags->pattern_count; i++) {
        int ret = regcomp(&(*compiled_patterns)[i], flags->patterns[i], cflags);
        if (ret != 0) {
            char errbuf[256];
            regerror(ret, &(*compiled_patterns)[i], errbuf, sizeof(errbuf));
            fprintf(stderr, "s21_grep: Invalid regular expression: %s\n", errbuf);
            return -1;
        }
    }
    
    return 0;
}

void free_patterns(regex_t *compiled_patterns, int count) {
    for (int i = 0; i < count; i++) {
        regfree(&compiled_patterns[i]);
    }
    free(compiled_patterns);
}

void process_grep_file(const char *filename, GrepFlags *flags, regex_t *compiled_patterns, int num_patterns, bool print_filename) {
    FILE *file;
    
    if (strcmp(filename, "-") == 0) {
        file = stdin;
    } else {
        file = fopen(filename, "r");
        if (file == NULL) {
            if (!flags->silent) {
                fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
            }
            return;
        }
    }
    
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;
    int line_num = 0;
    int match_count = 0;
    bool file_matched = false;
    
    while ((nread = getline(&line, &len, file)) != -1) {
        line_num++;
        bool matched = false;
        
        // Check if line matches any pattern
        for (int i = 0; i < num_patterns; i++) {
            if (regexec(&compiled_patterns[i], line, 0, NULL, 0) == 0) {
                matched = true;
                break;
            }
        }
        
        // Apply invert match
        if (flags->invert_match) {
            matched = !matched;
        }
        
        if (matched) {
            match_count++;
            file_matched = true;
            
            // For -l flag, we just need to know if file matched
            if (flags->files_only) {
                break;
            }
            
            // For -c flag, just count
            if (flags->count_only) {
                continue;
            }
            
            // Print output
            if (print_filename && !flags->no_filename) {
                printf("%s:", filename);
            }
            if (flags->line_number) {
                printf("%d:", line_num);
            }
            
            if (flags->only_matching) {
                // Print only matching parts
                for (int i = 0; i < num_patterns; i++) {
                    regmatch_t pmatch;
                    if (regexec(&compiled_patterns[i], line, 1, &pmatch, 0) == 0) {
                        for (int j = (int)pmatch.rm_so; j < (int)pmatch.rm_eo; j++) {
                            putchar(line[j]);
                        }
                        putchar('\n');
                    }
                }
            } else {
                printf("%s", line);
            }
        }
    }
    
    free(line);
    
    if (flags->count_only) {
        printf("%d\n", match_count);
    }
    
    if (flags->files_only && file_matched) {
        printf("%s\n", filename);
    }
    
    if (file != stdin) {
        fclose(file);
    }
}

int main(int argc, char *argv[]) {
    GrepFlags flags;
    int pattern_start, file_start;
    
    parse_grep_flags(argc, argv, &flags, &pattern_start, &file_start);
    
    // Need at least a pattern
    if (flags.pattern_count == 0) {
        fprintf(stderr, "s21_grep: Usage: s21_grep [OPTION]... PATTERNS [FILE]...\n");
        return 1;
    }
    
    // Compile patterns
    regex_t *compiled_patterns;
    if (compile_patterns(&flags, &compiled_patterns) != 0) {
        return 1;
    }
    
    // Determine if we should print filenames
    bool print_filename = (file_start != -1 && argc - file_start > 1) || (file_start == -1 && flags.no_filename == false);
    if (flags.no_filename) {
        print_filename = false;
    }
    if (flags.files_only || flags.count_only) {
        print_filename = true;
    }
    
    // Process files
    if (file_start == -1) {
        // No files specified, read from stdin
        process_grep_file("-", &flags, compiled_patterns, flags.pattern_count, false);
    } else {
        for (int i = file_start; i < argc; i++) {
            process_grep_file(argv[i], &flags, compiled_patterns, flags.pattern_count, print_filename);
        }
    }
    
    // Cleanup
    free_patterns(compiled_patterns, flags.pattern_count);
    if (flags.patterns) {
        free(flags.patterns);
    }
    
    return 0;
}
