#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_inclusion.h"
#include "preprocessor.h"

int main(int argc, char *argv[])
{
    FILE *output;
    char output_name[1024];
    size_t name_length;
    MacroTable macros = { .count = 0 };

    if (argc != 2) {
        printf("Usage: %s inputfile.c\n", argv[0]);
        return 1;
    }

    name_length = strlen(argv[1]);

    if (name_length + 3 >= sizeof(output_name)) {
        printf("Error: file name is too long.\n");
        return 1;
    }

    /* Change the .c extension to .i. */
    if (name_length >= 2 &&
        strcmp(argv[1] + name_length - 2, ".c") == 0) {
        memcpy(output_name, argv[1], name_length - 2);
        strcpy(output_name + name_length - 2, ".i");
    } else {
        snprintf(output_name, sizeof(output_name), "%s.i", argv[1]);
    }

    output = fopen(output_name, "w");
    if (output == NULL) {
        perror("Error creating output file");
        return 1;
    }

    if (!process_file(argv[1], output, &macros)) {
        fclose(output);
        remove(output_name);
        return 1;
    }

    fclose(output);
    printf("Output file created: %s\n", output_name);

    return 0;
}
