#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdio.h>

#define MAX_MACROS 100
#define MAX_NAME 128
#define MAX_VALUE 1024
#define MAX_LINE 4096

typedef struct {
    char name[MAX_NAME];
    char value[MAX_VALUE];
    int is_function;
    int param_count;
    char params[10][MAX_NAME];
} Macro;

typedef struct {
    Macro items[MAX_MACROS];
    int count;
} MacroTable;

#endif
