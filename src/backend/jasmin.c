#include "jasmin.h"

#include <stdio.h>

static int slot(Operand x, int variables)
{
    return x.kind == O_TEMP ? 1 + variables + x.id : 1 + x.id;
}

static void load(FILE *out, Operand x, int variables)
{
    if (x.kind == O_CONST) fprintf(out, "    ldc %d\n", x.value);
    else fprintf(out, "    iload %d\n", slot(x, variables));
}

int jasmin_write(const Tac *tac, FILE *out, const char *class_name)
{
    int variables = 0, line = 0;
    for (const Quad *q = tac->first; q; q = q->next) {
        Operand x[] = {q->arg1, q->arg2, q->result};
        for (int i = 0; i < 3; ++i)
            if (x[i].kind == O_VAR && x[i].id + 1 > variables) variables = x[i].id + 1;
    }
    if (1L + variables + tac->next_temp > 65535) {
        fputs("JVM local slot limit exceeded\n", stderr);
        return 0;
    }
    fprintf(out, ".class public %s\n.super java/lang/Object\n\n"
                 ".method public static main([Ljava/lang/String;)V\n", class_name);
    fprintf(out, "    .limit stack 2\n    .limit locals %d\n", 1 + variables + tac->next_temp);

    for (const Quad *q = tac->first; q; q = q->next, ++line) {
        switch (q->op) {
        case Q_DECL:
            fputs("    iconst_0\n", out);
            break;
        case Q_COPY:
            load(out, q->arg1, variables);
            break;
        case Q_ADD: case Q_MUL:
            load(out, q->arg1, variables); load(out, q->arg2, variables);
            fputs(q->op == Q_ADD ? "    iadd\n" : "    imul\n", out);
            break;
        case Q_GT: case Q_GE: case Q_EQ:
            load(out, q->arg1, variables); load(out, q->arg2, variables);
            fprintf(out, "    if_icmp%s True%d\n    iconst_0\n    goto Join%d\n"
                         "True%d:\n    iconst_1\nJoin%d:\n",
                    q->op == Q_GT ? "gt" : q->op == Q_GE ? "ge" : "eq",
                    line, line, line, line);
            break;
        case Q_LABEL:
            fprintf(out, "L%d:\n", q->result.id);
            continue;
        case Q_GOTO:
            fprintf(out, "    goto_w L%d\n", q->result.id);
            continue;
        case Q_IF: case Q_IFFALSE:
            load(out, q->arg1, variables);
            fprintf(out, "    if%s Next%d\n    goto_w L%d\nNext%d:\n",
                    q->op == Q_IF ? "eq" : "ne", line, q->result.id, line);
            continue;
        case Q_PRINT:
            fputs("    getstatic java/lang/System/out Ljava/io/PrintStream;\n", out);
            load(out, q->arg1, variables);
            fprintf(out, "    invokevirtual java/io/PrintStream/println(%c)V\n",
                    q->arg1.type == TYPE_BOOL ? 'Z' : 'I');
            continue;
        }
        fprintf(out, "    istore %d\n", slot(q->result, variables));
    }
    fputs("    return\n.end method\n", out);
    return !fflush(out) && !ferror(out);
}
