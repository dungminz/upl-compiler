#include "ast.h"
#include "semantic.h"
#include "tac.h"

#include <stdio.h>
#include <string.h>

extern int yyparse(void);
extern FILE *yyin;
extern Node *root;
extern int lexical_errors;

int main(int argc, char **argv)
{
    int tac_only = argc > 1 && strcmp(argv[1], "--tac") == 0;
    const char *input = argc > 1 + tac_only ? argv[1 + tac_only] : NULL;
    if (argc > 2 + tac_only) {
        fprintf(stderr, "Usage: %s [--tac] [file.upl]\n", argv[0]);
        return 2;
    }

    if (input) {
        yyin = fopen(input, "r");
        if (!yyin) {
            perror(input);
            return 2;
        }
    }

    int parse_status = yyparse();
    int semantic_errors = 0;
    if (parse_status == 0 && root && !lexical_errors && !syntax_errors)
        semantic_errors = semantic_check(root);
    if (parse_status == 0 && root && !lexical_errors && !syntax_errors && !semantic_errors) {
        if (!tac_only) {
            puts("=== AST ===");
            ast_print(root, 0);
            puts("\n=== TAC ===");
        }
        Tac tac = tac_generate(root);
        tac_print(&tac, stdout);
        tac_free(&tac);
    }

    fflush(stdout);
    if (!tac_only || parse_status || lexical_errors || syntax_errors || semantic_errors)
        fprintf(tac_only ? stderr : stdout,
                "\nSummary: %d lexical error(s), %d syntax error(s), %d semantic error(s)\n",
                lexical_errors, syntax_errors, semantic_errors);

    if (input) fclose(yyin);
    return (parse_status || lexical_errors || syntax_errors || semantic_errors) ? 1 : 0;
}
