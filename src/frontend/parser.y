%{
#include "ast.h"
#include "diag.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int yylex(void);
void yyerror(const char *s);
Node *root;
int syntax_errors = 0;
static Node *join(Node *a, Node *b)
{
    if (!a) return b;
    Node *p = a;
    while (p->next) p = p->next;
    p->next = b;
    return a;
}
%}
%locations
%union { char *str; int ival; Node *n; }
%token <str> ID
%token <ival> INT_LITERAL
%token BEGIN_T END_T INT_T BOOL_T IF_T THEN_T ELSE_T DO_T WHILE_T FOR_T PRINT_T
%token GT GE EQ ASSIGN PLUS STAR LPAREN RPAREN LBRACE RBRACE SEMI LEX_ERROR
%type <n> program stmt_list stmt decl assign block if_stmt dowhile_stmt for_stmt
%type <n> for_init for_cond for_update decl_no_semi assign_no_semi print_stmt
%type <n> condition value_expr relation expr term factor
%type <str> type
%left PLUS
%left STAR
%nonassoc IFX
%nonassoc ELSE_T
%start program
%%
program: BEGIN_T stmt_list END_T
          { root = node(N_PROGRAM, "UPL", @1.first_line, @1.first_column, $2, 0, 0, 0); }
       | BEGIN_T stmt_list error
          { root = node(N_PROGRAM, "UPL", @1.first_line, @1.first_column, $2, 0, 0, 0); }
       ;
stmt_list: { $$ = NULL; }
         | stmt_list stmt { $$ = join($1, $2); }
         | stmt_list error stmt { $$ = join($1, $3); }
         | stmt_list error SEMI { $$ = $1; }
         | stmt_list error RBRACE { $$ = $1; }
         ;
stmt: decl { $$ = $1; }
    | assign { $$ = $1; }
    | if_stmt { $$ = $1; }
    | dowhile_stmt { $$ = $1; }
    | for_stmt { $$ = $1; }
    | print_stmt { $$ = $1; }
    | block { $$ = $1; }
    ;
type: INT_T { $$ = "int"; } | BOOL_T { $$ = "bool"; };
decl: type ID SEMI
      { $$ = node(N_DECL, $1, @1.first_line, @1.first_column,
                  idnode($2, @2.first_line, @2.first_column), 0, 0, 0); }
    | type ID ASSIGN value_expr SEMI
      { $$ = node(N_DECL, $1, @1.first_line, @1.first_column,
                  idnode($2, @2.first_line, @2.first_column), $4, 0, 0); }
    ;
assign: ID ASSIGN value_expr SEMI
        { $$ = node(N_ASSIGN, $1, @1.first_line, @1.first_column, $3, 0, 0, 0); }
      ;
assign_no_semi: ID ASSIGN value_expr
        { $$ = node(N_ASSIGN, $1, @1.first_line, @1.first_column, $3, 0, 0, 0); }
      ;
decl_no_semi: type ID
        { $$ = node(N_DECL, $1, @1.first_line, @1.first_column,
                    idnode($2, @2.first_line, @2.first_column), 0, 0, 0); }
            | type ID ASSIGN value_expr
        { $$ = node(N_DECL, $1, @1.first_line, @1.first_column,
                    idnode($2, @2.first_line, @2.first_column), $4, 0, 0); }
            ;
block: LBRACE stmt_list RBRACE
        { $$ = node(N_BLOCK, 0, @1.first_line, @1.first_column, $2, 0, 0, 0); }
     ;
if_stmt: IF_T LPAREN condition RPAREN THEN_T block %prec IFX
          { $$ = node(N_IF, 0, @1.first_line, @1.first_column, $3, $6, 0, 0); }
       | IF_T LPAREN condition RPAREN THEN_T block ELSE_T block
          { $$ = node(N_IF, "else", @1.first_line, @1.first_column, $3, $6, $8, 0); }
       ;
dowhile_stmt: DO_T block WHILE_T LPAREN condition RPAREN SEMI
              { $$ = node(N_DOWHILE, 0, @1.first_line, @1.first_column, $2, $5, 0, 0); }
            ;
for_stmt: FOR_T LPAREN for_init SEMI for_cond SEMI for_update RPAREN block
          { $$ = node(N_FOR, 0, @1.first_line, @1.first_column, $3, $5, $7, $9); }
        ;
for_init: decl_no_semi { $$ = $1; }
        | assign_no_semi { $$ = $1; }
        | { $$ = NULL; }
        ;
for_cond: condition { $$ = $1; } | { $$ = NULL; };
for_update: assign_no_semi { $$ = $1; } | { $$ = NULL; };
print_stmt: PRINT_T LPAREN value_expr RPAREN SEMI
            { $$ = node(N_PRINT, 0, @1.first_line, @1.first_column, $3, 0, 0, 0); }
          ;
condition: relation { $$ = $1; }
         | ID { $$ = idnode($1, @1.first_line, @1.first_column); }
         ;
value_expr: relation { $$ = $1; } | expr { $$ = $1; };
relation: expr GT expr
          { $$ = node(N_BINOP, ">", @2.first_line, @2.first_column, $1, $3, 0, 0); }
        | expr GE expr
          { $$ = node(N_BINOP, ">=", @2.first_line, @2.first_column, $1, $3, 0, 0); }
        | expr EQ expr
          { $$ = node(N_BINOP, "==", @2.first_line, @2.first_column, $1, $3, 0, 0); }
        ;
expr: expr PLUS term
      { $$ = node(N_BINOP, "+", @2.first_line, @2.first_column, $1, $3, 0, 0); }
    | term { $$ = $1; }
    ;
term: term STAR factor
      { $$ = node(N_BINOP, "*", @2.first_line, @2.first_column, $1, $3, 0, 0); }
    | factor { $$ = $1; }
    ;
factor: ID { $$ = idnode($1, @1.first_line, @1.first_column); }
      | INT_LITERAL { $$ = intnode($1, @1.first_line, @1.first_column); }
      | LPAREN expr RPAREN { $$ = $2; }
      ;
%%
void yyerror(const char *s)
{
    ++syntax_errors;
    diag_add("SYN", yylloc.first_line, "%s", s);
    fprintf(stderr, "Syntax error at %d:%d: %s\n",
            yylloc.first_line, yylloc.first_column, s);
}
