#ifndef UPL_TAC_H
#define UPL_TAC_H

#include "ast.h"

typedef enum { O_NONE, O_VAR, O_TEMP, O_CONST, O_LABEL } OperandKind;
typedef struct {
    OperandKind kind;
    int id, value;
    ValueType type;
    const char *name;
} Operand;

typedef enum {
    Q_DECL, Q_COPY, Q_ADD, Q_MUL, Q_GT, Q_GE, Q_EQ,
    Q_LABEL, Q_GOTO, Q_IF, Q_IFFALSE, Q_PRINT
} TacOp;

typedef struct Quad {
    TacOp op;
    Operand arg1, arg2, result;
    struct Quad *next;
} Quad;

typedef struct {
    Quad *first, *last;
    int next_temp, next_label;
} Tac;

Tac tac_generate(Node *root); /* Call only after successful semantic_check. */
void tac_print(const Tac *tac, FILE *out);
void tac_free(Tac *tac);

#endif
