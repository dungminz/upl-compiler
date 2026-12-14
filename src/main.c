#include "ast.h"
#include "semantic.h"
#include "tac.h"
#include "jasmin.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>

extern int yyparse(void);
extern FILE *yyin;
extern Node *root;
extern int lexical_errors;

int main(int argc, char **argv)
{
    const char *input = argc > 1 ? argv[1] : NULL;
    if (argc > 2) {
        fprintf(stderr, "Usage: %s [file.upl]\n", argv[0]);
        return 2;
    }
    if (input && !(yyin = fopen(input, "r"))) {
        perror(input);
        return 2;
    }

    int parse_status = yyparse(), semantic_errors = 0, output_status = 0;
    if (!parse_status && root && !lexical_errors && !syntax_errors)
        semantic_errors = semantic_check(root);
    if (!parse_status && root && !lexical_errors && !syntax_errors && !semantic_errors) {
        Tac tac = tac_generate(root);
        const char *name = input ? strrchr(input, '/') : NULL;
        name = name ? name + 1 : input ? input : "UplMain";
        char *class_name = strdup(name);
        char *dot = strrchr(class_name, '.');
        if (dot) *dot = '\0';
        char *tac_path = malloc(strlen(class_name) + 11), *j_path = malloc(strlen(class_name) + 9);
        sprintf(tac_path, "build/%s.tac", class_name);
        sprintf(j_path, "build/%s.j", class_name);
        if (mkdir("build", 0777) && errno != EEXIST) { perror("build"); output_status = 2; }
        FILE *tf = output_status ? NULL : fopen(tac_path, "w");
        FILE *jf = output_status ? NULL : fopen(j_path, "w");
        if (!output_status && (!tf || !jf)) { perror("build output"); output_status = 2; }
        else if (!output_status) { tac_print(&tac, tf); output_status = jasmin_write(&tac, jf, class_name) ? 0 : 2; }
        if (tf) fclose(tf);
        if (jf) fclose(jf);
        free(tac_path); free(j_path);
        if (!output_status && !jasmin_write(&tac, stdout, class_name)) output_status = 2;
        free(class_name);
        tac_free(&tac);
    }

    if (parse_status || lexical_errors || syntax_errors || semantic_errors)
        fprintf(stderr, "Summary: %d lexical error(s), %d syntax error(s), %d semantic error(s)\n",
                lexical_errors, syntax_errors, semantic_errors);
    if (input) fclose(yyin);
    return output_status ? output_status :
           (parse_status || lexical_errors || syntax_errors || semantic_errors) ? 1 : 0;
}
