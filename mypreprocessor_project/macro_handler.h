#ifndef MACRO_HANDLER_H
#define MACRO_HANDLER_H

#include "preprocessor.h"

int define_macro(const char *line, MacroTable *macros);
void expand_macros(const char *line, char *output,
                   const MacroTable *macros);

#endif
