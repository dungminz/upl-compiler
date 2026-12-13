#include "ast.h"
#include "semantic.h"
#include "tac.h"
#include "jasmin.h"

#include <stdio.h>
#include <string.h>

extern int yyparse(void);
extern FILE *yyin;
extern Node *root;
extern int lexical_errors;

int main(int argc, char **argv)
{
    int frontend = argc > 1 && strcmp(argv[1], "--frontend") == 0;
    int tac_only = argc > 1 && strcmp(argv[1], "--tac") == 0;
    int jasmin_only = argc > 1 && strcmp(argv[1], "--jasmin") == 0;
    int mode = frontend || tac_only || jasmin_only;
    const char *input = argc > 1 + mode ? argv[1 + mode] : NULL;
    if (argc > 2 + mode) {
        fprintf(stderr, "Usage: %s [--frontend | --tac | --jasmin] [file.upl]\n", argv[0]);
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
    int output_status = 0;
    if (parse_status == 0 && root && !lexical_errors && !syntax_errors && !semantic_errors) {
        if (frontend) {
            puts("=== Semantic Analysis: OK ===");
        } else if (!tac_only && !jasmin_only) {
            puts("=== AST ===");
            ast_print(root, 0);
            puts("\n=== TAC ===");
        }
        if (!frontend) {
            Tac tac = tac_generate(root);
            if (jasmin_only) output_status = jasmin_write(&tac, stdout) ? 0 : 2;
            else tac_print(&tac, stdout);
            tac_free(&tac);
        }
    }

    fflush(stdout);
    if ((!mode) || parse_status || lexical_errors || syntax_errors || semantic_errors)
        fprintf((tac_only || jasmin_only) ? stderr : stdout,
                "\nSummary: %d lexical error(s), %d syntax error(s), %d semantic error(s)\n",
                lexical_errors, syntax_errors, semantic_errors);

    if (input) fclose(yyin);
    return output_status ? output_status : (parse_status || lexical_errors || syntax_errors || semantic_errors) ? 1 : 0;
}
