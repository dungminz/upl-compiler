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

typedef enum {
    TY_UNKNOWN,
    TY_INT,
    TY_BOOL
} Type;

typedef struct Node {
    NodeKind kind;
    char *text;
    int value, line, col;
    struct Node *a, *b, *c, *d, *next;
} Node;

Node *node(NodeKind, const char *, int, int, Node *, Node *, Node *, Node *);
Node *idnode(const char *, int, int);
Node *intnode(int, int, int);
void ast_print(Node *, int);
void semantic_check(Node *);

extern int syntax_errors, semantic_errors;

#endif
