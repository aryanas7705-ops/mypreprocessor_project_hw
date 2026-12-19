#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
cat > tests/test_input.c <<'EOF'
#include <tests/test_header.h>
#define VALUE 5
#define TWICE(x) ((x) + (x))
int main(void) {
    int n = TWICE(VALUE); // remove this comment
    char *s = "not // a comment";
    /* block comment */
    return n + INCLUDED + (s[0] == 'x');
}
EOF
cat > tests/test_header.h <<'EOF'
#define INCLUDED 3
EOF
./mypreprocessor tests/test_input.c
test -f tests/test_input.i
grep -q 'int n = ((5) + (5));' tests/test_input.i
grep -q 'return n + 3' tests/test_input.i
grep -q '"not // a comment"' tests/test_input.i
if grep -q 'remove this comment\|block comment' tests/test_input.i; then echo 'FAIL: comment remains'; exit 1; fi
gcc -std=c11 -Wall -Wextra -pedantic -fsyntax-only tests/test_input.i
rm -f tests/test_input.c tests/test_input.i tests/test_header.h
echo 'All tests passed.'
