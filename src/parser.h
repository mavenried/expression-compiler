#ifndef PARSER_H
#define PARSER_H

#include "ast.h"
#include "lexer.h"

#define MAX_VARS 64

typedef struct {
    char names[MAX_VARS][32];
    int count;
} VarTable;

Node *parse(const Token *tokens, VarTable *vars);

#endif
