#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "comment_removal.h"
#include "file_inclusion.h"
#include "macro_handler.h"

#define MAX_SOURCE_SIZE (1024 * 1024)
#define MAX_INCLUDE_DEPTH 20

static int process_file_level(const char *filename, FILE *output,
                              MacroTable *macros, int depth)
{
    FILE *input;
    long file_size;
    char *source;
    char *clean_source;
    char *line;
    char *next_line;
    int success = 1;

    if (depth > MAX_INCLUDE_DEPTH) {
        fprintf(stderr, "Error: too many nested include files.\n");
        return 0;
    }

    input = fopen(filename, "r");
    if (input == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'.\n", filename);
        return 0;
    }

    if (fseek(input, 0, SEEK_END) != 0 ||
        (file_size = ftell(input)) < 0 ||
        file_size > MAX_SOURCE_SIZE ||
        fseek(input, 0, SEEK_SET) != 0) {
        fprintf(stderr, "Error: cannot read file '%s'.\n", filename);
        fclose(input);
        return 0;
    }

    source = malloc((size_t)file_size + 1);
    clean_source = malloc((size_t)file_size * 2 + 2);

    if (source == NULL || clean_source == NULL) {
        fprintf(stderr, "Error: not enough memory.\n");
        free(source);
        free(clean_source);
        fclose(input);
        return 0;
    }

    if (fread(source, 1, (size_t)file_size, input) !=
        (size_t)file_size) {
        fprintf(stderr, "Error: failed to read '%s'.\n", filename);
        free(source);
        free(clean_source);
        fclose(input);
        return 0;
    }

    source[file_size] = '\0';
    fclose(input);

    remove_comments(source, clean_source);
    free(source);

    line = clean_source;

    while (line != NULL && *line != '\0') {
        char *directive;
        char expanded_line[MAX_LINE];

        next_line = strchr(line, '\n');
        if (next_line != NULL) {
            *next_line = '\0';
            next_line++;
        }

        directive = line;
        while (*directive == ' ' || *directive == '\t') {
            directive++;
        }

        if (*directive == '#') {
            char *word = directive + 1;

            while (*word == ' ' || *word == '\t') {
                word++;
            }

            if (strncmp(word, "include", 7) == 0 &&
                (word[7] == ' ' || word[7] == '\t')) {
                char *file_name;
                char *end;

                word += 7;
                while (*word == ' ' || *word == '\t') {
                    word++;
                }

                if (*word != '<') {
                    fprintf(stderr,
                            "Error: use #include <filename> in '%s'.\n",
                            filename);
                    success = 0;
                    break;
                }

                file_name = word + 1;
                end = strchr(file_name, '>');

                if (end == NULL || end == file_name) {
                    fprintf(stderr, "Error: invalid include in '%s'.\n",
                            filename);
                    success = 0;
                    break;
                }

                *end = '\0';

                if (!process_file_level(file_name, output, macros,
                                        depth + 1)) {
                    success = 0;
                    break;
                }
            } else if (strncmp(word, "define", 6) == 0 &&
                       (word[6] == ' ' || word[6] == '\t')) {
                if (define_macro(directive, macros) < 0) {
                    fprintf(stderr, "Error: invalid macro in '%s'.\n",
                            filename);
                    success = 0;
                    break;
                }
            } else {
                fprintf(stderr, "Error: unsupported directive: %s\n",
                        directive);
                success = 0;
                break;
            }
        } else {
            expand_macros(line, expanded_line, macros);
            fprintf(output, "%s\n", expanded_line);
        }

        line = next_line;
    }

    free(clean_source);
    return success;
}

int process_file(const char *filename, FILE *output, MacroTable *macros)
{
    return process_file_level(filename, output, macros, 0);
}
