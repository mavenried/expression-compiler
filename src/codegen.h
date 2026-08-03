#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdio.h>

#include "ast.h"
#include "parser.h"

void codegen_emit(FILE *out, const Node *root, const VarTable *vars);

#endif
