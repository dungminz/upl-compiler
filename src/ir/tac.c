#include "tac.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Operand item(OperandKind kind, int id, int value, ValueType type, const char *name)
{
    return (Operand){kind, id, value, type, name};
}

static Operand none(void) { return item(O_NONE, 0, 0, TYPE_BAD, NULL); }
static Operand label(int id) { return item(O_LABEL, id, 0, TYPE_BAD, NULL); }
static Operand variable(Node *n)
{
    return item(O_VAR, n->symbol_id, 0, n->type, n->text);
}

static void emit(Tac *tac, TacOp op, Operand a, Operand b, Operand result)
{
    Quad *q = calloc(1, sizeof(*q));
    if (!q) { fputs("Fatal error: out of memory\n", stderr); exit(EXIT_FAILURE); }
    *q = (Quad){op, a, b, result, NULL};
    if (tac->last) tac->last->next = q;
    else tac->first = q;
    tac->last = q;
}

static Operand expression(Tac *tac, Node *n)
{
    if (n->kind == N_INT) return item(O_CONST, 0, n->value, TYPE_INT, NULL);
    if (n->kind == N_ID) return variable(n);

    Operand a = expression(tac, n->a), b = expression(tac, n->b);
    TacOp op = Q_EQ;
    ValueType type = TYPE_BOOL;
    if (strcmp(n->text, "+") == 0) { op = Q_ADD; type = TYPE_INT; }
    else if (strcmp(n->text, "*") == 0) { op = Q_MUL; type = TYPE_INT; }
    else if (strcmp(n->text, ">") == 0) op = Q_GT;
    else if (strcmp(n->text, ">=") == 0) op = Q_GE;
    Operand result = item(O_TEMP, tac->next_temp++, 0, type, NULL);
    emit(tac, op, a, b, result);
    return result;
}

static void statements(Tac *tac, Node *list);

static void statement(Tac *tac, Node *n)
{
    Operand empty = none();
    int start, end;
    switch (n->kind) {
    case N_DECL:
        emit(tac, Q_DECL, empty, empty, variable(n->a));
        if (n->b) emit(tac, Q_COPY, expression(tac, n->b), empty, variable(n->a));
        break;
    case N_ASSIGN:
        emit(tac, Q_COPY, expression(tac, n->a), empty, variable(n));
        break;
    case N_BLOCK:
        statements(tac, n->a);
        break;
    case N_IF:
        start = tac->next_label++;
        emit(tac, Q_IFFALSE, expression(tac, n->a), empty, label(start));
        statement(tac, n->b);
        if (n->c) {
            end = tac->next_label++;
            emit(tac, Q_GOTO, empty, empty, label(end));
            emit(tac, Q_LABEL, empty, empty, label(start));
            statement(tac, n->c);
            emit(tac, Q_LABEL, empty, empty, label(end));
        } else emit(tac, Q_LABEL, empty, empty, label(start));
        break;
    case N_DOWHILE:
        start = tac->next_label++;
        emit(tac, Q_LABEL, empty, empty, label(start));
        statement(tac, n->a);
        emit(tac, Q_IF, expression(tac, n->b), empty, label(start));
        break;
    case N_FOR:
        if (n->a) statement(tac, n->a);
        start = tac->next_label++;
        end = tac->next_label++;
        emit(tac, Q_LABEL, empty, empty, label(start));
        if (n->b) emit(tac, Q_IFFALSE, expression(tac, n->b), empty, label(end));
        statement(tac, n->d);
        if (n->c) statement(tac, n->c);
        emit(tac, Q_GOTO, empty, empty, label(start));
        emit(tac, Q_LABEL, empty, empty, label(end));
        break;
    case N_PRINT:
        emit(tac, Q_PRINT, expression(tac, n->a), empty, empty);
        break;
    default:
        break;
    }
}

static void statements(Tac *tac, Node *list)
{
    for (Node *n = list; n; n = n->next) statement(tac, n);
}

Tac tac_generate(Node *root)
{
    Tac tac = {0};
    if (root) statements(&tac, root->a);
    return tac;
}

static void print_item(FILE *out, Operand x)
{
    switch (x.kind) {
    case O_VAR: fprintf(out, "%s@%d", x.name, x.id); break;
    case O_TEMP: fprintf(out, "t%d", x.id); break;
    case O_CONST: fprintf(out, "%d", x.value); break;
    case O_LABEL: fprintf(out, "L%d", x.id); break;
    default: break;
    }
}

void tac_print(const Tac *tac, FILE *out)
{
    static const char *ops[] = {"", "", "+", "*", ">", ">=", "=="};
    for (const Quad *q = tac->first; q; q = q->next) {
        switch (q->op) {
        case Q_DECL:
            fprintf(out, "decl %s ", q->result.type == TYPE_INT ? "int" : "bool");
            print_item(out, q->result);
            break;
        case Q_COPY:
            print_item(out, q->result); fputs(" = ", out); print_item(out, q->arg1);
            break;
        case Q_ADD: case Q_MUL: case Q_GT: case Q_GE: case Q_EQ:
            print_item(out, q->result); fputs(" = ", out);
            print_item(out, q->arg1); fprintf(out, " %s ", ops[q->op]);
            print_item(out, q->arg2);
            break;
        case Q_LABEL: print_item(out, q->result); fputc(':', out); break;
        case Q_GOTO: fputs("goto ", out); print_item(out, q->result); break;
        case Q_IF: case Q_IFFALSE:
            fputs(q->op == Q_IF ? "if " : "ifFalse ", out);
            print_item(out, q->arg1); fputs(" goto ", out); print_item(out, q->result);
            break;
        case Q_PRINT: fputs("print ", out); print_item(out, q->arg1); break;
        }
        fputc('\n', out);
    }
}

void tac_free(Tac *tac)
{
    Quad *q = tac->first;
    while (q) { Quad *next = q->next; free(q); q = next; }
    tac->first = tac->last = NULL;
}
