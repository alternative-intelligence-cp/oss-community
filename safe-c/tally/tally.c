// tally -- count bytes, words and lines from standard input.
//
// A small Safe C example: it reads up to a fixed capacity of stdin into an
// owned heap buffer and counts with a plain byte loop. It is written to show
// three annotations doing real work:
//   _Owned          the buffer has exactly one owner, freed by name
//   __counted_by    the counting function's every index is checked
//                   against the count it was handed
//   _Nullable       the malloc result is checked before it is used
//
// Build:  clang -fsafe-c tally.c -o tally
// Run:    ./tally < input.txt

#include <stdio.h>
#include <stdlib.h>

#define CAP 1048576

static int is_space(unsigned char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

static void count(const char *__counted_by(n) p, size_t n,
                  size_t *words_out, size_t *lines_out) {
    size_t words = 0;
    size_t lines = 0;
    int in_word = 0;
    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)p[i];
        if (c == '\n') lines++;
        if (is_space(c)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            words++;
        }
    }
    *words_out = words;
    *lines_out = lines;
}

int main(void) {
    char *_Owned buf = malloc(CAP);
    if (buf == NULL) {
        fprintf(stderr, "tally: out of memory\n");
        return 1;
    }
    size_t n = fread(buf, 1, CAP, stdin);

    size_t words = 0;
    size_t lines = 0;
    count(buf, n, &words, &lines);

    printf("%zu %zu %zu\n", n, words, lines);
    free(buf);
    return 0;
}
