#ifndef UPL_DIAG_H
#define UPL_DIAG_H

typedef struct {
    const char *code;
    int line;
    char *message;
} Diagnostic;

void diag_add(const char *code, int line, const char *format, ...);
int diag_count(void);
const Diagnostic *diag_get(int index);
void diag_clear(void);

#endif
