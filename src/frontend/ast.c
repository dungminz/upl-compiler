#include "ast.h"

#include <stdlib.h>
#include <string.h>

static void *checked_calloc(size_t count, size_t size)
{
    void *p = calloc(count, size);
    if (!p) {
        fprintf(stderr, "Fatal error: out of memory while building AST\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

static char *checked_strdup(const char *s)
{
    char *copy = strdup(s);
    if (!copy) {
        fprintf(stderr, "Fatal error: out of memory while building AST\n");
        exit(EXIT_FAILURE);
    }
    return copy;
}

Node *node(NodeKind k, const char *t, int l, int c,
           Node *a, Node *b, Node *cc, Node *d)
{
    Node *n = checked_calloc(1, sizeof(*n));
    n->kind = k;
    n->text = t ? checked_strdup(t) : NULL;
    n->line = l;
    n->col = c;
    n->symbol_id = -1;
    n->type = TYPE_BAD;
    n->a = a;
    n->b = b;
    n->c = cc;
    n->d = d;
    return n;
}

Node *idnode(const char *t, int l, int c)
{
    return node(N_ID, t, l, c, 0, 0, 0, 0);
}

Node *intnode(int v, int l, int c)
{
    Node *n = node(N_INT, 0, l, c, 0, 0, 0, 0);
    n->value = v;
    return n;
}

static const char *names[] = {
    "Program", "StatementList", "Declaration", "Assignment", "Block",
    "If", "DoWhile", "For", "Print", "BinaryOp", "Identifier",
    "Integer", "Empty", "Error"
};

void ast_print(Node *n, int depth)
{
    for (; n; n = n->next) {
        for (int i = 0; i < depth; i++) {
            printf("  ");
        }

        printf("%s", names[n->kind]);
        if (n->text) {
            printf("(%s)", n->text);
        }
        if (n->kind == N_INT) {
            printf("(%d)", n->value);
        }
        printf(" @%d:%d\n", n->line, n->col);

        if (n->a) ast_print(n->a, depth + 1);
        if (n->b) ast_print(n->b, depth + 1);
        if (n->c) ast_print(n->c, depth + 1);
        if (n->d) ast_print(n->d, depth + 1);
    }
}
