#include <stdio.h>
#include <assert.h>

#define MAX(x,y) ((x) > (y) ? (x) : (y))
#define MIN(x,y) ((x) < (y) ? (x) : (y))
#define BETWEEN(v, down, up) (((v) >= (down)) && ((v) < (up)))

int cgetline(FILE *f, char *dst, size_t buffer_size) {
    buffer_size -= 1; // Allocate a character for \0

    int ch;

    while ((ch = fgetc(f)) != EOF && ch != '\n') {
        *dst++ = ch;
        buffer_size--;
        assert(buffer_size > 0); // Directly crash if buffer is too small
    }

    *dst = '\0';
    return ch;
}
