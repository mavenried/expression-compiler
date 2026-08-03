#ifndef LEXER_H
#define LEXER_H

typedef enum {
    TOK_NUM,
    TOK_IDENT,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_EOF
} TokenKind;

#define IDENT_MAX 32

typedef struct {
    TokenKind kind;
    long num;
    char ident[IDENT_MAX];
    int pos;
} Token;

int lex(const char *src, Token *out, int cap);

const char *token_kind_name(TokenKind kind);

#endif
