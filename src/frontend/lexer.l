%option noyywrap noinput nounput
%{
#include "ast.h"
#include "diag.h"
#include "parser.tab.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int lexical_errors = 0;
static int lex_line = 1;
static int lex_col = 1;

static void track_location(void)
{
    yylloc.first_line = lex_line;
    yylloc.first_column = lex_col;
    for (int i = 0; i < yyleng; ++i) {
        unsigned char ch = (unsigned char)yytext[i];
        if (ch == '\r') {
            if (i + 1 >= yyleng || yytext[i + 1] != '\n') {
                ++lex_line;
                lex_col = 1;
            }
        } else if (ch == '\n') {
            ++lex_line;
            lex_col = 1;
        } else {
            ++lex_col;
        }
    }
    yylloc.last_line = lex_line;
    yylloc.last_column = lex_col > 1 ? lex_col - 1 : 1;
}

#define YY_USER_ACTION track_location();

static void lexical_error(const char *message)
{
    ++lexical_errors;
    diag_add("LEX", yylloc.first_line, "%s", message);
    fprintf(stderr, "Lexical error at %d:%d: %s\n",
            yylloc.first_line, yylloc.first_column, message);
}
%}

IDCH [A-Za-z]+[0-9]*
%%
[ \t\r\n]+                 ;
"//"[^\r\n]*              ;
"/*"([^*]|\*+[^*/])*"*/" ;
"begin"                    return BEGIN_T;
"end"                      return END_T;
"int"                      return INT_T;
"bool"                     return BOOL_T;
"if"                       return IF_T;
"then"                     return THEN_T;
"else"                     return ELSE_T;
"do"                       return DO_T;
"while"                    return WHILE_T;
"for"                      return FOR_T;
"print"                    return PRINT_T;
">="                       return GE;
"=="                       return EQ;
">"                        return GT;
"="                        return ASSIGN;
"+"                        return PLUS;
"*"                        return STAR;
"("                        return LPAREN;
")"                        return RPAREN;
"{"                        return LBRACE;
"}"                        return RBRACE;
";"                        return SEMI;
{IDCH}                     { yylval.str = strdup(yytext);
                               if (!yylval.str) { fputs("Fatal error: out of memory while scanning identifier\n", stderr); exit(EXIT_FAILURE); }
                               return ID;
                           }
[0-9]+                     {
                               errno = 0;
                               long value = strtol(yytext, NULL, 10);
                               if (errno == ERANGE || value > INT_MAX) {
                                   lexical_error("integer literal is out of range");
                                   return LEX_ERROR;
                               }
                               yylval.ival = (int)value;
                               return INT_LITERAL;
                           }
"/*"([^*]|\*+[^*/])*    { lexical_error("unterminated block comment"); return LEX_ERROR; }
.                          { char message[96];
                             snprintf(message, sizeof(message), "unsupported character '%s'", yytext);
                             lexical_error(message);
                             return LEX_ERROR;
                           }
%%
