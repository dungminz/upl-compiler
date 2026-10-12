CC=gcc
CFLAGS=-std=gnu11 -Wall -Wextra -g
SRC=src
all: upl
upl: parser.tab.c lex.yy.c $(SRC)/ast.c $(SRC)/semantic.c $(SRC)/main.c
	$(CC) $(CFLAGS) -I$(SRC) -o $@ parser.tab.c lex.yy.c $(SRC)/ast.c $(SRC)/semantic.c $(SRC)/main.c
parser.tab.c parser.tab.h: $(SRC)/parser.y
	bison -d -o parser.tab.c $(SRC)/parser.y
lex.yy.c: $(SRC)/lexer.l parser.tab.h
	flex -o lex.yy.c $(SRC)/lexer.l
clean:
	rm -f upl parser.tab.c parser.tab.h lex.yy.c
	rm -r upl.dSYM
.PHONY: all clean
