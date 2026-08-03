#ifndef AST_H
#define AST_H

typedef enum {
    NODE_NUM,
    NODE_VAR,
    NODE_NEG,
    NODE_BINOP
} NodeKind;

typedef enum {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV
} BinOpKind;

typedef struct Node {
    NodeKind kind;

    long num;

    int var_index;
    char var_name[32];

    BinOpKind op;
    struct Node *left;
    struct Node *right;
} Node;

Node *node_new_num(long value);
Node *node_new_var(const char *name, int index);
Node *node_new_neg(Node *child);
Node *node_new_binop(BinOpKind op, Node *left, Node *right);

const char *binop_symbol(BinOpKind op);

void ast_print(const Node *node);
void ast_free(Node *node);

#endif
