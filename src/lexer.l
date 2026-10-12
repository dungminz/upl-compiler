%option noyywrap yylineno
%{
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int lex_col=1, token_line=1, token_col=1;
#define YY_USER_ACTION do { token_line=yylineno; token_col=lex_col; for(int _i=0; yytext[_i]; _i++) { if(yytext[_i]=='\n'){lex_col=1;} else lex_col++; } } while(0);
%}
IDCH [A-Za-z]+[0-9]*
%%
[ \t\r]+                 ;
\n                       ;
"//"[^\n]*               ;
"/*"([^*]|\*+[^*/])*"*/" ;
"begin"                  return BEGIN_T;
"end"                    return END_T;
"int"                    return INT_T;
"bool"                   return BOOL_T;
"if"                     return IF_T;
"then"                   return THEN_T;
"else"                   return ELSE_T;
"do"                     return DO_T;
"while"                  return WHILE_T;
"for"                    return FOR_T;
"print"                  return PRINT_T;
">="                     return GE;
"=="                     return EQ;
">"                      return GT;
"="                      return ASSIGN;
"+"                      return PLUS;
"*"                      return STAR;
"("                      return LPAREN;
")"                      return RPAREN;
"{"                      return LBRACE;
"}"                      return RBRACE;
";"                      return SEMI;
{IDCH}                   { yylval.str=strdup(yytext); return ID; }
[0-9]+                   { yylval.ival=atoi(yytext); return INT_LITERAL; }
"/*"([^*]|\*+[^*/])*    { fprintf(stderr,"Lexical error at %d:%d: unterminated block comment\n",token_line,token_col); }
.                        { fprintf(stderr,"Lexical error at %d:%d: unsupported character '%s'\n",token_line,token_col,yytext); }
%%
