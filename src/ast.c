#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"

static Node *node_alloc(NodeKind kind) {
    Node *n = calloc(1, sizeof(Node));
    if (!n) {
        perror("calloc");
        exit(1);
    }
    n->kind = kind;
    return n;
}

Node *node_new_num(long value) {
    Node *n = node_alloc(NODE_NUM);
    n->num = value;
    return n;
}

Node *node_new_var(const char *name, int index) {
    Node *n = node_alloc(NODE_VAR);
    n->var_index = index;
    strncpy(n->var_name, name, sizeof(n->var_name) - 1);
    return n;
}

Node *node_new_neg(Node *child) {
    Node *n = node_alloc(NODE_NEG);
    n->left = child;
    return n;
}

Node *node_new_binop(BinOpKind op, Node *left, Node *right) {
    Node *n = node_alloc(NODE_BINOP);
    n->op = op;
    n->left = left;
    n->right = right;
    return n;
}

const char *binop_symbol(BinOpKind op) {
    switch (op) {
        case OP_ADD: return "+";
        case OP_SUB: return "-";
        case OP_MUL: return "*";
        case OP_DIV: return "/";
    }
    return "?";
}

static void print_indent(int depth) {
    for (int i = 0; i < depth; i++) printf("  ");
}

static void print_node(const Node *n, int depth) {
    print_indent(depth);
    switch (n->kind) {
        case NODE_NUM:
            printf("Num(%ld)\n", n->num);
            break;
        case NODE_VAR:
            printf("Var(%s)\n", n->var_name);
            break;
        case NODE_NEG:
            printf("Neg\n");
            print_node(n->left, depth + 1);
            break;
        case NODE_BINOP:
            printf("BinOp(%s)\n", binop_symbol(n->op));
            print_node(n->left, depth + 1);
            print_node(n->right, depth + 1);
            break;
    }
}

void ast_print(const Node *node) {
    print_node(node, 0);
}

void ast_free(Node *node) {
    if (!node) return;
    ast_free(node->left);
    ast_free(node->right);
    free(node);
}
