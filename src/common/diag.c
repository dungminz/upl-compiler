#include "diag.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static Diagnostic *items;
static int count;
static int capacity;

void diag_add(const char *code, int line, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    va_list copy;
    va_copy(copy, args);
    int length = vsnprintf(NULL, 0, format, copy);
    va_end(copy);
    if (length < 0) { va_end(args); return; }
    char *message = malloc((size_t)length + 1);
    if (!message) { va_end(args); return; }
    vsnprintf(message, (size_t)length + 1, format, args);
    va_end(args);

    if (count == capacity) {
        int next = capacity ? capacity * 2 : 8;
        Diagnostic *grown = realloc(items, (size_t)next * sizeof(*items));
        if (!grown) { free(message); return; }
        items = grown;
        capacity = next;
    }
    items[count++] = (Diagnostic){code, line, message};
}

int diag_count(void) { return count; }

const Diagnostic *diag_get(int index)
{
    return index >= 0 && index < count ? &items[index] : NULL;
}

void diag_clear(void)
{
    for (int i = 0; i < count; ++i) free(items[i].message);
    free(items);
    items = NULL;
    count = capacity = 0;
}
