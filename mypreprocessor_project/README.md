# My Preprocessor

This project is a small C preprocessor made for the requirements in the project PDF.

It reads a C file, removes comments, handles include files and replaces macros. The
processed code is saved in a new file with the `.i` extension.

## Files in this project

- `main.c` - starts the program and creates the output file.
- `preprocessor.h` - contains the macro structure and common definitions.
- `comment_removal.c` and `comment_removal.h` - remove comments.
- `file_inclusion.c` and `file_inclusion.h` - read files and handle `#include`.
- `macro_handler.c` and `macro_handler.h` - store and expand macros.
- `Makefile` - compiles all source files.
- `inputfile.c` and `myheader.h` - example files.
- `tests/run_tests.sh` - checks the main features.

## Compile and run

Open the project folder in Ubuntu and run:

```bash
make
./mypreprocessor inputfile.c
```

The program creates `inputfile.i`. To see the output:

```bash
cat inputfile.i
```

Run the tests:

```bash
make test
```

Remove generated files:

```bash
make clean
```

## Features covered

- Single-line comments (`//`)
- Multi-line comments (`/* ... */`)
- Header inclusion using `#include <filename>`
- Simple macros, for example `#define PI 3.14`
- Macros with arguments, for example `#define SQUARE(x) ((x) * (x))`
- Output file with `.i` extension

This is a learning project. It supports the features listed above, not every feature
available in the full C preprocessor.
