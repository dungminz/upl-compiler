#ifndef UPL_AST_H
#define UPL_AST_H

#include <stdio.h>

typedef enum {
    N_PROGRAM,
    N_LIST,
    N_DECL,
    N_ASSIGN,
    N_BLOCK,
    N_IF,
    N_DOWHILE,
    N_FOR,
    N_PRINT,
    N_BINOP,
    N_ID,
    N_INT,
    N_EMPTY,
    N_ERROR
} NodeKind;

typedef enum { TYPE_BAD = -1, TYPE_INT, TYPE_BOOL } ValueType;

typedef struct Node {
    NodeKind kind;
    char *text;
    int value, line, col, symbol_id;
    ValueType type;
    struct Node *a, *b, *c, *d, *next;
} Node;

Node *node(NodeKind, const char *, int, int, Node *, Node *, Node *, Node *);
Node *idnode(const char *, int, int);
Node *intnode(int, int, int);
void ast_write(Node *, FILE *, int);
void ast_print(Node *, int);

extern int syntax_errors;

#endif
