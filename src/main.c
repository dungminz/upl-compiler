#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
extern int yyparse(void); extern FILE *yyin; extern Node *root;
int main(int argc,char**argv){if(argc>2){fprintf(stderr,"Usage: %s [file.upl]\n",argv[0]);return 2;}if(argc==2){yyin=fopen(argv[1],"r");if(!yyin){perror(argv[1]);return 2;}}if(yyparse()==0 && root){puts("=== AST ===");ast_print(root,0);puts("=== Semantic analysis ===");semantic_check(root);}printf("\nSummary: %d syntax error(s), %d semantic error(s)\n",syntax_errors,semantic_errors);if(argc==2)fclose(yyin);return (syntax_errors||semantic_errors)?1:0;}
