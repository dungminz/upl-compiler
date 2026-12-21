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

void ast_write(Node *n, FILE *out, int depth)
{
    for (; n; n = n->next) {
        for (int i = 0; i < depth; i++) {
            fputs("  ", out);
        }

        fprintf(out, "%s", names[n->kind]);
        if (n->text) {
            fprintf(out, "(%s)", n->text);
        }
        if (n->kind == N_INT) {
            fprintf(out, "(%d)", n->value);
        }
        fprintf(out, " @%d:%d\n", n->line, n->col);

        if (n->a) ast_write(n->a, out, depth + 1);
        if (n->b) ast_write(n->b, out, depth + 1);
        if (n->c) ast_write(n->c, out, depth + 1);
        if (n->d) ast_write(n->d, out, depth + 1);
    }
}

void ast_print(Node *n, int depth)
{
    ast_write(n, stdout, depth);
}
