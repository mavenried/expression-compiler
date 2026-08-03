#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "lexer.h"

const char *token_kind_name(TokenKind kind) {
    switch (kind) {
        case TOK_NUM:    return "number";
        case TOK_IDENT:  return "identifier";
        case TOK_PLUS:   return "+";
        case TOK_MINUS:  return "-";
        case TOK_STAR:   return "*";
        case TOK_SLASH:  return "/";
        case TOK_LPAREN: return "(";
        case TOK_RPAREN: return ")";
        case TOK_EOF:    return "<eof>";
    }
    return "?";
}

int lex(const char *src, Token *out, int cap) {
    int n = 0;
    int i = 0;

    while (src[i] != '\0') {
        char c = src[i];

        if (isspace((unsigned char)c)) {
            i++;
            continue;
        }

        if (n >= cap - 1) {
            fprintf(stderr, "error: expression too long\n");
            return -1;
        }

        int start = i;

        if (isdigit((unsigned char)c)) {
            long value = 0;
            while (isdigit((unsigned char)src[i])) {
                value = value * 10 + (src[i] - '0');
                i++;
            }
            out[n] = (Token){0};
            out[n].kind = TOK_NUM;
            out[n].num = value;
            out[n].pos = start;
            n++;
            continue;
        }

        if (isalpha((unsigned char)c) || c == '_') {
            char buf[IDENT_MAX];
            int len = 0;
            while (isalnum((unsigned char)src[i]) || src[i] == '_') {
                if (len < IDENT_MAX - 1) buf[len++] = src[i];
                i++;
            }
            buf[len] = '\0';
            out[n] = (Token){0};
            out[n].kind = TOK_IDENT;
            strncpy(out[n].ident, buf, IDENT_MAX - 1);
            out[n].pos = start;
            n++;
            continue;
        }

        TokenKind kind;
        switch (c) {
            case '+': kind = TOK_PLUS;   break;
            case '-': kind = TOK_MINUS;  break;
            case '*': kind = TOK_STAR;   break;
            case '/': kind = TOK_SLASH;  break;
            case '(': kind = TOK_LPAREN; break;
            case ')': kind = TOK_RPAREN; break;
            default:
                fprintf(stderr, "error: unexpected character '%c' at position %d\n", c, start);
                return -1;
        }
        out[n] = (Token){0};
        out[n].kind = kind;
        out[n].pos = start;
        n++;
        i++;
    }

    if (n >= cap) {
        fprintf(stderr, "error: expression too long\n");
        return -1;
    }
    out[n] = (Token){0};
    out[n].kind = TOK_EOF;
    out[n].pos = i;
    n++;

    return n;
}
