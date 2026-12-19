#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "macro_handler.h"

static int is_name_start(char ch)
{
    return isalpha((unsigned char)ch) || ch == '_';
}

static int is_name_char(char ch)
{
    return isalnum((unsigned char)ch) || ch == '_';
}

static void skip_spaces(const char **text)
{
    while (**text == ' ' || **text == '\t') {
        (*text)++;
    }
}

static int find_macro(const MacroTable *macros, const char *name)
{
    int i;

    for (i = 0; i < macros->count; i++) {
        if (strcmp(macros->items[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int define_macro(const char *line, MacroTable *macros)
{
    const char *p = line;
    Macro new_macro;
    size_t length;

    memset(&new_macro, 0, sizeof(new_macro));

    skip_spaces(&p);
    if (*p++ != '#') {
        return 0;
    }

    skip_spaces(&p);
    if (strncmp(p, "define", 6) != 0 || is_name_char(p[6])) {
        return 0;
    }

    p += 6;
    skip_spaces(&p);

    if (!is_name_start(*p)) {
        return -1;
    }

    length = 0;
    while (is_name_char(*p)) {
        if (length + 1 >= sizeof(new_macro.name)) {
            return -1;
        }
        new_macro.name[length++] = *p++;
    }
    new_macro.name[length] = '\0';

    /* A function-like macro has '(' immediately after its name. */
    if (*p == '(') {
        int count = 0;

        new_macro.is_function = 1;
        p++;
        skip_spaces(&p);

        while (*p != ')') {
            char parameter[MAX_NAME];
            size_t i = 0;
            int j;

            if (!is_name_start(*p)) {
                return -1;
            }

            while (is_name_char(*p)) {
                if (i + 1 >= sizeof(parameter)) {
                    return -1;
                }
                parameter[i++] = *p++;
            }
            parameter[i] = '\0';

            for (j = 0; j < count; j++) {
                if (strcmp(new_macro.params[j], parameter) == 0) {
                    return -1;
                }
            }

            if (count >= 10) {
                return -1;
            }

            strcpy(new_macro.params[count++], parameter);
            skip_spaces(&p);

            if (*p == ',') {
                p++;
                skip_spaces(&p);
            } else if (*p != ')') {
                return -1;
            }
        }

        p++;
        new_macro.param_count = count;
    }

    skip_spaces(&p);
    length = strlen(p);

    while (length > 0 &&
           (p[length - 1] == '\n' || p[length - 1] == '\r')) {
        length--;
    }

    if (length >= sizeof(new_macro.value)) {
        return -1;
    }

    memcpy(new_macro.value, p, length);
    new_macro.value[length] = '\0';

    {
        int old_index = find_macro(macros, new_macro.name);

        if (old_index >= 0) {
            macros->items[old_index] = new_macro;
        } else {
            if (macros->count >= MAX_MACROS) {
                return -1;
            }
            macros->items[macros->count++] = new_macro;
        }
    }

    return 1;
}

static void replace_parameters(const char *text, const Macro *macro,
                               char args[10][MAX_LINE],
                               char *output, size_t output_size)
{
    size_t i = 0;
    size_t j = 0;
    int in_string = 0;
    int in_character = 0;
    int escape = 0;

    while (text[i] != '\0' && j + 1 < output_size) {
        if (in_string || in_character) {
            char ch = text[i++];
            output[j++] = ch;

            if (escape) {
                escape = 0;
            } else if (ch == '\\') {
                escape = 1;
            } else if (in_string && ch == '"') {
                in_string = 0;
            } else if (in_character && ch == '\'') {
                in_character = 0;
            }
            continue;
        }

        if (text[i] == '"') {
            in_string = 1;
            output[j++] = text[i++];
        } else if (text[i] == '\'') {
            in_character = 1;
            output[j++] = text[i++];
        } else if (is_name_start(text[i])) {
            size_t start = i;
            size_t word_length;
            char word[MAX_NAME];
            const char *replacement = NULL;
            int k;

            while (is_name_char(text[i])) {
                i++;
            }

            word_length = i - start;
            if (word_length >= sizeof(word)) {
                word_length = sizeof(word) - 1;
            }

            memcpy(word, text + start, word_length);
            word[word_length] = '\0';

            for (k = 0; k < macro->param_count; k++) {
                if (strcmp(word, macro->params[k]) == 0) {
                    replacement = args[k];
                    break;
                }
            }

            if (replacement != NULL) {
                size_t count = strlen(replacement);

                if (count >= output_size - j) {
                    count = output_size - j - 1;
                }
                memcpy(output + j, replacement, count);
                j += count;
            } else {
                size_t count = i - start;

                if (count >= output_size - j) {
                    count = output_size - j - 1;
                }
                memcpy(output + j, text + start, count);
                j += count;
            }
        } else {
            output[j++] = text[i++];
        }
    }

    output[j] = '\0';
}

static int read_arguments(const char **p, char args[10][MAX_LINE],
                          int *argument_count)
{
    int depth = 0;
    int argument = 0;
    int in_string = 0;
    int in_character = 0;
    int escape = 0;
    size_t length = 0;

    (*p)++; /* Skip the opening parenthesis. */

    while (**p != '\0') {
        char ch = *(*p)++;

        if (in_string || in_character) {
            if (length + 1 < MAX_LINE) {
                args[argument][length++] = ch;
            }

            if (escape) {
                escape = 0;
            } else if (ch == '\\') {
                escape = 1;
            } else if (in_string && ch == '"') {
                in_string = 0;
            } else if (in_character && ch == '\'') {
                in_character = 0;
            }
            continue;
        }

        if (ch == '"') {
            in_string = 1;
        } else if (ch == '\'') {
            in_character = 1;
        } else if (ch == '(') {
            depth++;
        } else if (ch == ')') {
            if (depth == 0) {
                args[argument][length] = '\0';
                *argument_count = (length == 0 && argument == 0)
                                      ? 0 : argument + 1;
                return 1;
            }
            depth--;
        } else if (ch == ',' && depth == 0) {
            args[argument][length] = '\0';
            argument++;

            if (argument >= 10) {
                return 0;
            }

            length = 0;
            continue;
        }

        if (length + 1 < MAX_LINE) {
            args[argument][length++] = ch;
        }
    }

    return 0;
}

static void expand_pass(const char *line, char *output, size_t output_size,
                        const MacroTable *macros, int depth)
{
    size_t i = 0;
    size_t j = 0;
    int in_string = 0;
    int in_character = 0;
    int escape = 0;

    if (depth > 20) {
        snprintf(output, output_size, "%s", line);
        return;
    }

    while (line[i] != '\0' && j + 1 < output_size) {
        if (in_string || in_character) {
            char ch = line[i++];
            output[j++] = ch;

            if (escape) {
                escape = 0;
            } else if (ch == '\\') {
                escape = 1;
            } else if (in_string && ch == '"') {
                in_string = 0;
            } else if (in_character && ch == '\'') {
                in_character = 0;
            }
            continue;
        }

        if (line[i] == '"') {
            in_string = 1;
            output[j++] = line[i++];
            continue;
        }

        if (line[i] == '\'') {
            in_character = 1;
            output[j++] = line[i++];
            continue;
        }

        if (is_name_start(line[i])) {
            size_t start = i;
            size_t name_length;
            char name[MAX_NAME];
            char replacement[MAX_LINE];
            char args[10][MAX_LINE];
            int macro_index;
            int argument_count = 0;

            while (is_name_char(line[i])) {
                i++;
            }

            name_length = i - start;
            if (name_length >= sizeof(name)) {
                name_length = sizeof(name) - 1;
            }

            memcpy(name, line + start, name_length);
            name[name_length] = '\0';

            macro_index = find_macro(macros, name);

            if (macro_index < 0) {
                size_t count = i - start;

                if (count >= output_size - j) {
                    count = output_size - j - 1;
                }
                memcpy(output + j, line + start, count);
                j += count;
                continue;
            }

            {
                const Macro *macro = &macros->items[macro_index];

                if (!macro->is_function) {
                    snprintf(replacement, sizeof(replacement), "%s",
                             macro->value);
                } else {
                    const char *p = line + i;

                    while (*p == ' ' || *p == '\t') {
                        p++;
                    }

                    if (*p != '(' ||
                        !read_arguments(&p, args, &argument_count) ||
                        argument_count != macro->param_count) {
                        size_t count = i - start;

                        if (count >= output_size - j) {
                            count = output_size - j - 1;
                        }
                        memcpy(output + j, line + start, count);
                        j += count;
                        continue;
                    }

                    i = (size_t)(p - line);
                    replace_parameters(macro->value, macro, args,
                                       replacement, sizeof(replacement));
                }
            }

            {
                char expanded[MAX_LINE];
                size_t count;

                expand_pass(replacement, expanded, sizeof(expanded),
                            macros, depth + 1);

                count = strlen(expanded);
                if (count >= output_size - j) {
                    count = output_size - j - 1;
                }

                memcpy(output + j, expanded, count);
                j += count;
            }
        } else {
            output[j++] = line[i++];
        }
    }

    output[j] = '\0';
}

void expand_macros(const char *line, char *output,
                   const MacroTable *macros)
{
    expand_pass(line, output, MAX_LINE, macros, 0);
}
