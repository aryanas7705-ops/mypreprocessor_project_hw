#ifndef FILE_INCLUSION_H
#define FILE_INCLUSION_H

#include <stdio.h>
#include "preprocessor.h"

int process_file(const char *filename, FILE *output, MacroTable *macros);

#endif
