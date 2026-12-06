#include "ast.h"
#include "semantic.h"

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
    int semantic_errors = 0;
    if (parse_status == 0 && root && !lexical_errors && !syntax_errors)
        semantic_errors = semantic_check(root);
    if (parse_status == 0 && root && !lexical_errors && !syntax_errors && !semantic_errors) {
        puts("=== AST ===");
        ast_print(root, 0);
    }

    fflush(stdout);
    printf("\nSummary: %d lexical error(s), %d syntax error(s), %d semantic error(s)\n",
           lexical_errors, syntax_errors, semantic_errors);

    if (argc == 2) {
        fclose(yyin);
    }

    return (parse_status || lexical_errors || syntax_errors || semantic_errors) ? 1 : 0;
}
