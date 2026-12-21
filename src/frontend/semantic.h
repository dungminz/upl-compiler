#ifndef UPL_SEMANTIC_H
#define UPL_SEMANTIC_H

#include "ast.h"

typedef struct {
    int id;
    const char *name;
    ValueType type;
    int scope;
    int line;
} SemanticSymbol;

/* Returns the number of semantic errors. */
int semantic_check(Node *root);
int semantic_symbol_count(void);
const SemanticSymbol *semantic_symbol_at(int index);
void semantic_clear(void);

#endif
