CC=gcc
CFLAGS=-std=gnu11 -Wall -Wextra -g
FRONT=src/frontend
IR=src/ir
BACKEND=src/backend
COMMON=src/common
BUILD=build
INCLUDES=-I$(BUILD) -I$(FRONT) -I$(IR) -I$(BACKEND) -I$(COMMON)
all: upl
upl: $(BUILD)/parser.tab.c $(BUILD)/lex.yy.c $(COMMON)/diag.c $(COMMON)/diag.h $(FRONT)/ast.c $(FRONT)/semantic.c $(IR)/tac.c $(BACKEND)/jasmin.c src/main.c $(FRONT)/ast.h $(FRONT)/semantic.h $(IR)/tac.h $(BACKEND)/jasmin.h
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $(BUILD)/parser.tab.c $(BUILD)/lex.yy.c $(COMMON)/diag.c $(FRONT)/ast.c $(FRONT)/semantic.c $(IR)/tac.c $(BACKEND)/jasmin.c src/main.c
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/parser.tab.c $(BUILD)/parser.tab.h: $(FRONT)/parser.y | $(BUILD)
	bison -d -o $(BUILD)/parser.tab.c $(FRONT)/parser.y
$(BUILD)/lex.yy.c: $(FRONT)/lexer.l $(BUILD)/parser.tab.h | $(BUILD)
	flex -o $(BUILD)/lex.yy.c $(FRONT)/lexer.l
clean:
	rm -rf $(BUILD) upl upl.dSYM
	find . -path './examples' -prune -o -type f \( -name '*.class' -o -name '*.tac' -o -name '*.j' -o -name '*.log' -o -name '*.ast' \) -exec rm -f {} +
.PHONY: all clean
