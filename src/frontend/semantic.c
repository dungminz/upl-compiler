#include "semantic.h"
#include "diag.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Symbol {
    const char *name;
    ValueType type;
    int id, scope, line, col, active;
    struct Symbol *next;
} Symbol;

static Symbol *symbols;
static int scope, next_scope, next_symbol, errors, symbol_count;

static const char *type_name(ValueType type)
{
    return type == TYPE_INT ? "int" : type == TYPE_BOOL ? "bool" : "invalid";
}

static void error(Node *n, const char *fmt, ...)
{
    va_list args;
    ++errors;
    char message[1024];
    va_start(args, fmt);
    vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);
    diag_add("SEM", n->line, "%s", message);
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

static ValueType expression(Node *n)
{
    if (!n) return TYPE_BAD;
    if (n->kind == N_INT) return TYPE_INT;
    if (n->kind == N_ID) {
        Symbol *s = lookup(n->text);
        if (s) {
            n->symbol_id = s->id;
            n->type = s->type;
            return s->type;
        }
        error(n, "variable '%s' is not declared", n->text);
        return TYPE_BAD;
    }
    if (n->kind == N_BINOP) {
        ValueType left = expression(n->a), right = expression(n->b);
        if (left == TYPE_BAD || right == TYPE_BAD) return TYPE_BAD;
        if (strcmp(n->text, "==") == 0) {
            if (left == right) return TYPE_BOOL;
            error(n, "'==' requires operands of the same type (got %s and %s)",
                  type_name(left), type_name(right));
        } else {
            if (left == TYPE_INT && right == TYPE_INT)
                return strcmp(n->text, "+") == 0 || strcmp(n->text, "*") == 0 ? TYPE_INT : TYPE_BOOL;
            error(n, "'%s' requires int operands (got %s and %s)",
                  n->text, type_name(left), type_name(right));
        }
    }
    return TYPE_BAD;
}

static void expect(Node *n, ValueType actual, ValueType wanted, const char *where)
{
    if (actual != TYPE_BAD && actual != wanted)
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
    ValueType actual;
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
            *s = (Symbol){n->a->text, strcmp(n->text, "int") == 0 ? TYPE_INT : TYPE_BOOL,
                          next_symbol++, scope, n->a->line, n->a->col, 1, symbols};
            symbols = s;
            ++symbol_count;
        }
        n->a->symbol_id = s->id;
        n->a->type = s->type;
        if (n->b) {
            actual = expression(n->b);
            expect(n->b, actual, strcmp(n->text, "int") == 0 ? TYPE_INT : TYPE_BOOL,
                   "initializer");
        }
        break;
    case N_ASSIGN:
        s = lookup(n->text);
        if (!s) error(n, "variable '%s' is not declared", n->text);
        else {
            n->symbol_id = s->id;
            n->type = s->type;
        }
        actual = expression(n->a);
        if (s) expect(n->a, actual, s->type, "assignment");
        break;
    case N_BLOCK:
        block(n);
        break;
    case N_IF:
        expect(n->a, expression(n->a), TYPE_BOOL, "if condition");
        block(n->b);
        if (n->c) block(n->c);
        break;
    case N_DOWHILE:
        block(n->a);
        expect(n->b, expression(n->b), TYPE_BOOL, "while condition");
        break;
    case N_FOR:
        parent = scope;
        scope = ++next_scope;
        if (n->a) statement(n->a);
        if (n->b) expect(n->b, expression(n->b), TYPE_BOOL, "for condition");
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
    semantic_clear();
    symbols = NULL;
    scope = next_scope = next_symbol = errors = symbol_count = 0;
    if (root) statements(root->a);
    return errors;
}

int semantic_symbol_count(void)
{
    return symbol_count;
}

const SemanticSymbol *semantic_symbol_at(int index)
{
    static SemanticSymbol result;
    if (index < 0 || index >= symbol_count) return NULL;
    Symbol *s = symbols;
    for (int i = symbol_count - index - 1; i > 0; --i) s = s->next;
    result = (SemanticSymbol){s->id, s->name, s->type, s->scope, s->line};
    return &result;
}

void semantic_clear(void)
{
    while (symbols) {
        Symbol *next = symbols->next;
        free(symbols);
        symbols = next;
    }
    symbol_count = 0;
}
