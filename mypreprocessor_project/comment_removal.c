#include "comment_removal.h"

/* Remove comments, but leave text inside quotes unchanged. */
void remove_comments(const char *source, char *output)
{
    int i = 0;
    int j = 0;
    int in_string = 0;
    int in_character = 0;
    int escape = 0;

    while (source[i] != '\0') {
        char ch = source[i];

        if (in_string || in_character) {
            output[j++] = ch;
            i++;

            if (escape) {
                escape = 0;
            } else if (ch == '\\') {
                escape = 1;
            } else if (in_string && ch == '"') {
                in_string = 0;
            } else if (in_character && ch == '\'') {
                in_character = 0;
            }
        } else if (ch == '"') {
            in_string = 1;
            output[j++] = source[i++];
        } else if (ch == '\'') {
            in_character = 1;
            output[j++] = source[i++];
        } else if (ch == '/' && source[i + 1] == '/') {
            /* Skip until the end of this line. */
            i += 2;
            while (source[i] != '\0' && source[i] != '\n') {
                i++;
            }
        } else if (ch == '/' && source[i + 1] == '*') {
            /* Keep newlines so the output stays readable. */
            i += 2;

            while (source[i] != '\0' &&
                   !(source[i] == '*' && source[i + 1] == '/')) {
                if (source[i] == '\n') {
                    output[j++] = '\n';
                }
                i++;
            }

            if (source[i] != '\0') {
                i += 2;
            }

            /* A comment separates tokens, just like a space. */
            if (j > 0 && output[j - 1] != ' ' &&
                output[j - 1] != '\n' && output[j - 1] != '\t') {
                output[j++] = ' ';
            }
        } else {
            output[j++] = source[i++];
        }
    }

    output[j] = '\0';
}
