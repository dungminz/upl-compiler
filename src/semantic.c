#include "semantic.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { BAD = -1, INT, BOOL } Type;

typedef struct Symbol {
    const char *name;
    Type type;
    int scope, line, col, active;
    struct Symbol *next;
} Symbol;

static Symbol *symbols;
static int scope, next_scope, errors;

static const char *type_name(Type type)
{
    return type == INT ? "int" : type == BOOL ? "bool" : "invalid";
}

static void error(Node *n, const char *fmt, ...)
{
    va_list args;
    ++errors;
    fprintf(stderr, "Semantic error at %d:%d: ", n->line, n->col);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fputc('\n', stderr);
}

static Symbol *lookup(const char *name)
{
    for (Symbol *s = symbols; s; s = s->next)
        if (s->active && strcmp(s->name, name) == 0) return s;
    return NULL;
}

static Type expression(Node *n)
{
    if (!n) return BAD;
    if (n->kind == N_INT) return INT;
    if (n->kind == N_ID) {
        Symbol *s = lookup(n->text);
        if (s) return s->type;
        error(n, "variable '%s' is not declared", n->text);
        return BAD;
    }
    if (n->kind == N_BINOP) {
        Type left = expression(n->a), right = expression(n->b);
        if (left == BAD || right == BAD) return BAD;
        if (strcmp(n->text, "==") == 0) {
            if (left == right) return BOOL;
            error(n, "'==' requires operands of the same type (got %s and %s)",
                  type_name(left), type_name(right));
        } else {
            if (left == INT && right == INT)
                return strcmp(n->text, "+") == 0 || strcmp(n->text, "*") == 0 ? INT : BOOL;
            error(n, "'%s' requires int operands (got %s and %s)",
                  n->text, type_name(left), type_name(right));
        }
    }
    return BAD;
}

static void expect(Node *n, Type actual, Type wanted, const char *where)
{
    if (actual != BAD && actual != wanted)
        error(n, "%s requires %s (got %s)", where, type_name(wanted), type_name(actual));
}

static void statements(Node *list);

static void leave_scope(int parent)
{
    for (Symbol *s = symbols; s; s = s->next)
        if (s->scope == scope) s->active = 0;
    scope = parent;
}

static void block(Node *body)
{
    int parent = scope;
    scope = ++next_scope;
    if (body) statements(body->a);
    leave_scope(parent);
}

static void statement(Node *n)
{
    Type actual;
    Symbol *s;
    int parent;
    switch (n->kind) {
    case N_DECL:
        s = lookup(n->a->text);
        if (s && s->scope == scope) {
            error(n->a, "duplicate declaration of '%s' (previously declared at %d:%d)",
                  n->a->text, s->line, s->col);
        } else {
            s = malloc(sizeof(*s));
            if (!s) { fputs("Fatal error: out of memory\n", stderr); exit(EXIT_FAILURE); }
            *s = (Symbol){n->a->text, strcmp(n->text, "int") == 0 ? INT : BOOL,
                          scope, n->a->line, n->a->col, 1, symbols};
            symbols = s;
        }
        if (n->b) {
            actual = expression(n->b);
            expect(n->b, actual, strcmp(n->text, "int") == 0 ? INT : BOOL,
                   "initializer");
        }
        break;
    case N_ASSIGN:
        s = lookup(n->text);
        if (!s) error(n, "variable '%s' is not declared", n->text);
        actual = expression(n->a);
        if (s) expect(n->a, actual, s->type, "assignment");
        break;
    case N_BLOCK:
        block(n);
        break;
    case N_IF:
        expect(n->a, expression(n->a), BOOL, "if condition");
        block(n->b);
        if (n->c) block(n->c);
        break;
    case N_DOWHILE:
        block(n->a);
        expect(n->b, expression(n->b), BOOL, "while condition");
        break;
    case N_FOR:
        parent = scope;
        scope = ++next_scope;
        if (n->a) statement(n->a);
        if (n->b) expect(n->b, expression(n->b), BOOL, "for condition");
        if (n->c) statement(n->c);
        block(n->d);
        leave_scope(parent);
        break;
    case N_PRINT:
        expression(n->a); /* Both int and bool are printable. */
        break;
    default:
        break;
    }
}

static void statements(Node *list)
{
    for (Node *n = list; n; n = n->next)
        statement(n);
}

int semantic_check(Node *root)
{
    symbols = NULL;
    scope = next_scope = errors = 0;
    if (root) statements(root->a);
    while (symbols) {
        Symbol *next = symbols->next;
        free(symbols);
        symbols = next;
    }
    return errors;
}
