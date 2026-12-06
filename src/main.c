#include "ast.h"

#include <stdio.h>
#include <stdlib.h>

extern int yyparse(void);
extern FILE *yyin;
extern Node *root;
extern int lexical_errors;

int main(int argc, char **argv)
{
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [file.upl]\n", argv[0]);
        return 2;
    }

    if (argc == 2) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror(argv[1]);
            return 2;
        }
    }

    int parse_status = yyparse();
    if (parse_status == 0 && root && !lexical_errors && !syntax_errors) {
        puts("=== AST ===");
        ast_print(root, 0);
    }

    fflush(stdout);
    printf("\nSummary: %d lexical error(s), %d syntax error(s)\n", lexical_errors, syntax_errors);

    if (argc == 2) {
        fclose(yyin);
    }

    return (parse_status || lexical_errors || syntax_errors) ? 1 : 0;
}
