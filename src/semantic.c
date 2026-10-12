#include "ast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Sym {
    char *name;
    Type type;
    int line, col;
    struct Sym *next;
} Sym;

typedef struct Scope {
    Sym *syms;
    struct Scope *parent;
} Scope;

static Scope *scope;
extern int semantic_errors;

static void err(Node *n, const char *msg, const char *name)
{
    semantic_errors++;
    fprintf(stderr, "Semantic error at %d:%d: ",
            n ? n->line : 0, n ? n->col : 0);
    fprintf(stderr, msg, name ? name : "");
    fputc('\n', stderr);
}

static void *checked_calloc(size_t count, size_t size);

static void push(void)
{
    Scope *s = checked_calloc(1, sizeof(*s));
    s->parent = scope;
    scope = s;
}

static void pop(void)
{
    if (scope) {
        scope = scope->parent;
    }
}

static Sym *lookup(const char *n)
{
    for (Scope *s = scope; s; s = s->parent) {
        for (Sym *x = s->syms; x; x = x->next) {
            if (!strcmp(x->name, n)) {
                return x;
            }
        }
    }
    return NULL;
}

static Type expr(Node *n);
static Type stmt(Node *n);

static Type expr(Node *n)
{
    if (!n) {
        return TY_UNKNOWN;
    }

    switch (n->kind) {
    case N_INT:
        return TY_INT;

    case N_ID: {
        Sym *s = lookup(n->text);
        if (!s) {
            err(n, "use of undeclared variable '%s'", n->text);
            return TY_UNKNOWN;
        }
        return s->type;
    }

    case N_BINOP: {
        Type a = expr(n->a);
        Type b = expr(n->b);

        if (!strcmp(n->text, "+") || !strcmp(n->text, "*")) {
            if ((a != TY_INT && a != TY_UNKNOWN) ||
                (b != TY_INT && b != TY_UNKNOWN)) {
                err(n, "operator '%s' requires integer operands", n->text);
            }
            return (a == TY_UNKNOWN || b == TY_UNKNOWN) ? TY_UNKNOWN : TY_INT;
        }

        if (!strcmp(n->text, ">") || !strcmp(n->text, ">=")) {
            if ((a != TY_INT && a != TY_UNKNOWN) ||
                (b != TY_INT && b != TY_UNKNOWN)) {
                err(n, "operator '%s' requires integer operands", n->text);
            }
            return (a == TY_UNKNOWN || b == TY_UNKNOWN) ? TY_UNKNOWN : TY_BOOL;
        }

        if (!strcmp(n->text, "==")) {
            if (a != TY_UNKNOWN && b != TY_UNKNOWN && a != b) {
                err(n, "operator '==' has incompatible operand types%s", "");
            }
            return (a == TY_UNKNOWN || b == TY_UNKNOWN) ? TY_UNKNOWN : TY_BOOL;
        }
    }

    default:
        return TY_UNKNOWN;
    }
}

static void *checked_calloc(size_t count, size_t size)
{
    void *p = calloc(count, size);
    if (!p) {
        fprintf(stderr, "Fatal error: out of memory while building symbol table\n");
        exit(EXIT_FAILURE);
    }
    return p;
}

static char *checked_strdup(const char *s)
{
    char *copy = strdup(s);
    if (!copy) {
        fprintf(stderr, "Fatal error: out of memory while building symbol table\n");
        exit(EXIT_FAILURE);
    }
    return copy;
}

static void declare(Node *n)
{
    const char *name = n->a ? n->a->text : "?";
    Type declared_type = n->text && !strcmp(n->text, "int") ? TY_INT : TY_BOOL;
    Type initializer_type = TY_UNKNOWN;

    if (n->b) {
        initializer_type = expr(n->b);
        if (initializer_type != TY_UNKNOWN && initializer_type != declared_type) {
            err(n, "initializer type does not match declaration of '%s'", name);
        }
    }

    for (Sym *s = scope->syms; s; s = s->next) {
        if (!strcmp(s->name, name)) {
            err(n, "duplicate declaration of '%s'", name);
            return;
        }
    }

    Sym *s = checked_calloc(1, sizeof(*s));
    s->name = checked_strdup(name);
    s->type = declared_type;
    s->line = n->line;
    s->col = n->col;
    s->next = scope->syms;
    scope->syms = s;
}

static Type stmt_one(Node *n)
{
    if (!n) {
        return TY_UNKNOWN;
    }

    switch (n->kind) {
    case N_LIST:
        stmt(n->a);
        break;

    case N_DECL:
        declare(n);
        break;

    case N_ASSIGN: {
        Sym *s = lookup(n->text);
        if (!s) {
            err(n, "assignment to undeclared variable '%s'", n->text);
        }
        Type t = expr(n->a);
        if (s && t != TY_UNKNOWN && t != s->type) {
            err(n, "assigned expression type does not match variable '%s'", n->text);
        }
        break;
    }

    case N_BLOCK:
        push();
        stmt(n->a);
        pop();
        break;

    case N_IF: {
        Type t = expr(n->a);
        if (t != TY_UNKNOWN && t != TY_BOOL) {
            err(n, "if condition must be boolean%s", "");
        }
        stmt(n->b);
        stmt(n->c);
        break;
    }

    case N_DOWHILE:
        stmt(n->a);
        {
            Type t = expr(n->b);
            if (t != TY_UNKNOWN && t != TY_BOOL) {
                err(n, "do-while condition must be boolean%s", "");
            }
        }
        break;

    case N_FOR:
        push();
        if (n->a) {
            stmt(n->a);
        }
        if (n->b) {
            Type t = expr(n->b);
            if (t != TY_UNKNOWN && t != TY_BOOL) {
                err(n, "for condition must be boolean%s", "");
            }
        }
        if (n->c) {
            stmt(n->c);
        }
        stmt(n->d);
        pop();
        break;

    case N_PRINT:
        expr(n->a);
        break;

    default:
        break;
    }

    return TY_UNKNOWN;
}

static Type stmt(Node *n)
{
    for (Node *p = n; p; p = p->next) {
        stmt_one(p);
    }
    return TY_UNKNOWN;
}

void semantic_check(Node *n)
{
    scope = NULL;
    push();
    stmt(n ? n->a : NULL);
    pop();
}
