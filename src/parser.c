#include <stdio.h>
#include <string.h>

#include "parser.h"

typedef struct {
    const Token *toks;
    int pos;
    VarTable *vars;
    int error;
} Parser;

static Token peek(Parser *p) { return p->toks[p->pos]; }
static Token advance(Parser *p) { return p->toks[p->pos++]; }

static int var_index(Parser *p, const char *name) {
    VarTable *vars = p->vars;
    for (int i = 0; i < vars->count; i++) {
        if (strcmp(vars->names[i], name) == 0) return i;
    }
    if (vars->count >= MAX_VARS) {
        fprintf(stderr, "error: too many distinct variables (max %d)\n", MAX_VARS);
        p->error = 1;
        return -1;
    }
    strncpy(vars->names[vars->count], name, sizeof(vars->names[0]) - 1);
    return vars->count++;
}

static Node *parse_expr(Parser *p);

static Node *parse_factor(Parser *p) {
    Token t = peek(p);

    if (t.kind == TOK_NUM) {
        advance(p);
        return node_new_num(t.num);
    }

    if (t.kind == TOK_IDENT) {
        advance(p);
        int idx = var_index(p, t.ident);
        if (idx < 0) return NULL;
        return node_new_var(t.ident, idx);
    }

    if (t.kind == TOK_MINUS) {
        advance(p);
        Node *child = parse_factor(p);
        if (!child) return NULL;
        return node_new_neg(child);
    }

    if (t.kind == TOK_LPAREN) {
        advance(p);
        Node *inner = parse_expr(p);
        if (!inner) return NULL;
        if (peek(p).kind != TOK_RPAREN) {
            fprintf(stderr, "error: expected ')' at position %d\n", peek(p).pos);
            p->error = 1;
            return NULL;
        }
        advance(p);
        return inner;
    }

    fprintf(stderr, "error: unexpected token '%s' at position %d\n",
            token_kind_name(t.kind), t.pos);
    p->error = 1;
    return NULL;
}

static Node *parse_term(Parser *p) {
    Node *left = parse_factor(p);
    if (!left) return NULL;

    for (;;) {
        Token t = peek(p);
        if (t.kind != TOK_STAR && t.kind != TOK_SLASH) break;
        advance(p);
        Node *right = parse_factor(p);
        if (!right) return NULL;
        left = node_new_binop(t.kind == TOK_STAR ? OP_MUL : OP_DIV, left, right);
    }
    return left;
}

static Node *parse_expr(Parser *p) {
    Node *left = parse_term(p);
    if (!left) return NULL;

    for (;;) {
        Token t = peek(p);
        if (t.kind != TOK_PLUS && t.kind != TOK_MINUS) break;
        advance(p);
        Node *right = parse_term(p);
        if (!right) return NULL;
        left = node_new_binop(t.kind == TOK_PLUS ? OP_ADD : OP_SUB, left, right);
    }
    return left;
}

Node *parse(const Token *tokens, VarTable *vars) {
    vars->count = 0;
    Parser p;
    p.toks = tokens;
    p.pos = 0;
    p.vars = vars;
    p.error = 0;

    Node *root = parse_expr(&p);
    if (p.error) return NULL;

    if (peek(&p).kind != TOK_EOF) {
        fprintf(stderr, "error: unexpected trailing token '%s' at position %d\n",
                token_kind_name(peek(&p).kind), peek(&p).pos);
        return NULL;
    }
    return root;
}
