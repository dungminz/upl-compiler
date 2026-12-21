#include "ast.h"
#include "semantic.h"
#include "tac.h"
#include "jasmin.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int yyparse(void);
extern FILE *yyin;
extern Node *root;
extern int lexical_errors;

int main(int argc, char **argv)
{
    enum { EMIT_FRONTEND, EMIT_TAC, EMIT_JASMIN } output;
    const char *input = NULL;
    int arg = 1;

    if (arg < argc && !strcmp(argv[arg], "--check")) output = EMIT_FRONTEND;
    else if (arg < argc && !strcmp(argv[arg], "--tac")) output = EMIT_TAC;
    else if (arg < argc && !strcmp(argv[arg], "--jasmin")) output = EMIT_JASMIN;
    else {
        fprintf(stderr, "Usage: %s --check|--tac|--jasmin [file.upl]\n", argv[0]);
        return 2;
    }
    ++arg;
    if (arg < argc) input = argv[arg++];
    if (arg != argc || (input && input[0] == '-' && input[1] == '-')) {
        fprintf(stderr, "Usage: %s --check|--tac|--jasmin [file.upl]\n", argv[0]);
        return 2;
    }
    if (input && !(yyin = fopen(input, "r"))) {
        perror(input);
        return 2;
    }

    int parse_error = yyparse();
    int semantic_errors = !parse_error && root && !lexical_errors && !syntax_errors
        ? semantic_check(root) : 0;
    int output_error = 0;
    if (!parse_error && !lexical_errors && !syntax_errors && !semantic_errors) {
        if (output != EMIT_FRONTEND) {
            Tac tac = tac_generate(root);
            if (output == EMIT_TAC) {
                tac_print(&tac, stdout);
                output_error = ferror(stdout);
            } else {
                output_error = !jasmin_write(&tac, stdout, "UplMain");
            }
            tac_free(&tac);
        }
    }

    if (output == EMIT_FRONTEND || parse_error || lexical_errors || syntax_errors || semantic_errors)
        fprintf(output == EMIT_FRONTEND ? stdout : stderr,
                "Summary: %d lexical error(s), %d syntax error(s), %d semantic error(s)\n",
                lexical_errors, syntax_errors, semantic_errors);
    if (input) fclose(yyin);
    return output_error ? 2 : parse_error || lexical_errors || syntax_errors || semantic_errors;
}
