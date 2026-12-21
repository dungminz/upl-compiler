#include "ast.h"
#include "diag.h"
#include "semantic.h"
#include "tac.h"
#include "jasmin.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

extern int yyparse(void);
extern FILE *yyin;
extern Node *root;
extern int lexical_errors;

static char *with_extension(const char *input, const char *extension,
                            char **class_name, char **directory)
{
    const char *slash = strrchr(input, '/');
    const char *base = slash ? slash + 1 : input;
    const char *dot = strrchr(base, '.');
    size_t stem_len = dot && dot != base ? (size_t)(dot - input) : strlen(input);
    size_t base_len = dot && dot != base ? (size_t)(dot - base) : strlen(base);
    char *path = malloc(stem_len + strlen(extension) + 1);
    if (!path) return NULL;
    memcpy(path, input, stem_len);
    strcpy(path + stem_len, extension);

    if (class_name) {
        *class_name = malloc(base_len + 1);
        if (!*class_name) { free(path); return NULL; }
        memcpy(*class_name, base, base_len);
        (*class_name)[base_len] = '\0';
    }
    if (directory) {
        size_t dir_len = slash ? (size_t)(slash - input) : 0;
        int root_dir = slash == input;
        *directory = malloc(dir_len + 2);
        if (!*directory) {
            free(path);
            if (class_name) { free(*class_name); *class_name = NULL; }
            return NULL;
        }
        if (root_dir) {
            (*directory)[0] = '/';
            (*directory)[1] = '\0';
        } else if (dir_len) {
            memcpy(*directory, input, dir_len);
            (*directory)[dir_len] = '\0';
        } else {
            (*directory)[0] = '.';
            (*directory)[1] = '\0';
        }
    }
    return path;
}

static int assemble(const char *directory, const char *jasmin_file)
{
    pid_t child = fork();
    if (child < 0) return 0;
    if (child == 0) {
        execlp("jasmin", "jasmin", "-d", directory, jasmin_file, (char *)NULL);
        _exit(127);
    }
    int status;
    if (waitpid(child, &status, 0) < 0) return 0;
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

static void json_string(FILE *out, const char *value)
{
    fputc('"', out);
    for (const unsigned char *p = (const unsigned char *)value; *p; ++p) {
        if (*p == '"' || *p == '\\') { fputc('\\', out); fputc(*p, out); }
        else if (*p < 0x20) fprintf(out, "\\u%04x", *p);
        else fputc(*p, out);
    }
    fputc('"', out);
}

static void json_operand(FILE *out, Operand value)
{
    switch (value.kind) {
    case O_VAR: fprintf(out, "\"v%d\"", value.id + 1); break;
    case O_TEMP: fprintf(out, "\"t%d\"", value.id + 1); break;
    case O_CONST: fprintf(out, "%d", value.value); break;
    case O_LABEL: fprintf(out, "\"L%d\"", value.id); break;
    default: fputs("null", out); break;
    }
}

static const char *tac_op_name(TacOp op)
{
    switch (op) {
    case Q_COPY: return "ASSIGN";
    case Q_ADD: return "ADD";
    case Q_MUL: return "MUL";
    case Q_GT: return "GT";
    case Q_GE: return "GE";
    case Q_EQ: return "EQ";
    case Q_LABEL: return "LABEL";
    case Q_GOTO: return "GOTO";
    case Q_IF: return "IF";
    case Q_IFFALSE: return "IFFALSE";
    case Q_PRINT: return "PRINT";
    case Q_DECL: default: return NULL;
    }
}

static void json_tac(FILE *out, const Tac *tac)
{
    int first = 1;
    fputc('[', out);
    for (const Quad *q = tac->first; q; q = q->next) {
        const char *op = tac_op_name(q->op);
        if (!op) continue;
        fprintf(out, "%s\n    [\"%s\", ", first ? "" : ",", op);
        json_operand(out, q->arg1);
        fputs(", ", out);
        json_operand(out, q->arg2);
        fputs(", ", out);
        json_operand(out, q->result);
        fputc(']', out);
        first = 0;
    }
    fputs(first ? "]" : "\n  ]", out);
}

static int write_log(const char *input, int failed, int symbols_available,
                     const Tac *tac, int tac_available)
{
    char *path = with_extension(input, ".log", NULL, NULL);
    if (!path) return 0;
    FILE *out = fopen(path, "w");
    if (!out) { perror(path); free(path); return 0; }
    const char *source = strrchr(input, '/');
    source = source ? source + 1 : input;
    fputs("{\n  \"source\": ", out);
    json_string(out, source);
    fprintf(out, ",\n  \"status\": \"%s\",\n  \"errors\": [", failed ? "failed" : "success");
    for (int i = 0; i < diag_count(); ++i) {
        const Diagnostic *d = diag_get(i);
        fprintf(out, "%s\n    {\"code\": ", i ? "," : "");
        json_string(out, d->code);
        fprintf(out, ", \"line\": ");
        if (d->line > 0) fprintf(out, "%d", d->line);
        else fputs("null", out);
        fputs(", \"message\": ", out);
        json_string(out, d->message);
        fputc('}', out);
    }
    fputs(diag_count() ? "\n  ],\n" : "],\n", out);
    fputs("  \"symbols\": ", out);
    if (!symbols_available) fputs("null", out);
    else {
        fputc('[', out);
        for (int i = 0; i < semantic_symbol_count(); ++i) {
            const SemanticSymbol *s = semantic_symbol_at(i);
            fprintf(out, "%s\n    {\"id\": \"v%d\", \"name\": ", i ? "," : "", s->id + 1);
            json_string(out, s->name);
            fprintf(out, ", \"type\": \"%s\", \"scope\": \"S%d\", \"line\": %d}",
                    s->type == TYPE_INT ? "int" : "bool", s->scope, s->line);
        }
        fputs(semantic_symbol_count() ? "\n  ]" : "]", out);
    }
    fputs(",\n  \"tac\": ", out);
    if (tac_available) json_tac(out, tac);
    else fputs("null", out);
    fputs("\n}\n", out);
    int ok = !ferror(out);
    if (fclose(out)) ok = 0;
    if (!ok) perror(path);
    free(path);
    return ok;
}

static int write_ast(const char *input, Node *root)
{
    char *path = with_extension(input, ".ast", NULL, NULL);
    if (!path) return 0;
    FILE *out = fopen(path, "w");
    if (!out) { perror(path); free(path); return 0; }
    ast_write(root, out, 0);
    int ok = !ferror(out);
    if (fclose(out)) ok = 0;
    if (!ok) perror(path);
    free(path);
    return ok;
}

static int compile_default(const char *input, const Tac *tac)
{
    char *class_name = NULL, *directory = NULL;
    char *tac_path = with_extension(input, ".tac", NULL, NULL);
    char *jasmin_path = with_extension(input, ".j", &class_name, &directory);
    if (!tac_path || !jasmin_path || !class_name || !directory) {
        fputs("Out of memory while preparing output paths\n", stderr);
        free(tac_path); free(jasmin_path); free(class_name); free(directory);
        return 0;
    }

    FILE *out = fopen(tac_path, "w");
    if (!out) { perror(tac_path); goto fail; }
    tac_print(tac, out);
    if (fclose(out)) { perror(tac_path); goto fail; }

    out = fopen(jasmin_path, "w");
    if (!out) { perror(jasmin_path); goto fail; }
    if (!jasmin_write(tac, out, class_name)) {
        fclose(out);
        diag_add("JVM", 0, "Jasmin generation failed");
        goto fail;
    }
    if (fclose(out)) { perror(jasmin_path); goto fail; }
    if (!assemble(directory, jasmin_path)) {
        fprintf(stderr, "Failed to assemble %s\n", jasmin_path);
        diag_add("JVM", 0, "Jasmin assembly failed");
        goto fail;
    }

    free(tac_path); free(jasmin_path); free(class_name); free(directory);
    return 1;

fail:
    free(tac_path); free(jasmin_path); free(class_name); free(directory);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 2 || (argv[1][0] == '-' && argv[1][1] == '-')) {
        fprintf(stderr, "Usage: %s file.upl\n", argv[0]);
        return 2;
    }
    const char *input = argv[1];
    if (input && !(yyin = fopen(input, "r"))) {
        perror(input);
        diag_add("OTH", 0, "Cannot open source file");
        write_log(input, 1, 0, NULL, 0);
        diag_clear();
        return 2;
    }

    int parse_error = yyparse();
    int output_error = 0;
    if (!parse_error && root && !lexical_errors && !syntax_errors)
        output_error = !write_ast(input, root);
    int semantic_ran = !parse_error && root && !lexical_errors && !syntax_errors;
    int semantic_errors = semantic_ran ? semantic_check(root) : 0;
    int tac_generated = 0;
    Tac generated_tac = {0};
    if (!parse_error && !lexical_errors && !syntax_errors && !semantic_errors) {
        generated_tac = tac_generate(root);
        tac_generated = 1;
        output_error = !compile_default(input, &generated_tac);
    }

    if (parse_error && !syntax_errors)
        diag_add("SYN", 0, "Parsing failed");
    if (output_error && !diag_count())
        diag_add("OTH", 0, "Output generation failed");

    if (parse_error || lexical_errors || syntax_errors || semantic_errors)
        fprintf(stderr, "Summary: %d lexical error(s), %d syntax error(s), %d semantic error(s)\n",
                lexical_errors, syntax_errors, semantic_errors);
    if (input) fclose(yyin);
    int failed = output_error || parse_error || lexical_errors || syntax_errors || semantic_errors;
    int log_error = input && !write_log(input, failed, semantic_ran,
                                        &generated_tac, tac_generated);
    tac_free(&generated_tac);
    semantic_clear();
    diag_clear();
    return log_error ? 2 : output_error ? 2 :
        parse_error || lexical_errors || syntax_errors || semantic_errors;
}
