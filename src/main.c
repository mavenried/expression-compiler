#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "codegen.h"

#define MAX_TOKENS 1024

static void usage(const char *prog) {
    fprintf(stderr,
        "usage: %s <expression> [-o output.s]\n\n"
        "  Compiles an arithmetic expression (+, -, *, /, parentheses, and\n"
        "  variables) into x86-64 assembly. Any variables in the expression\n"
        "  become command-line arguments of the compiled program, in order\n"
        "  of first appearance.\n\n"
        "  example:\n"
        "    %s \"4+4/3-22\"\n"
        "    %s \"a+b*2\"          # compiled program takes 2 args: a b\n",
        prog, prog, prog);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    const char *expr = argv[1];
    const char *out_path = "out.s";

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            out_path = argv[++i];
        } else {
            usage(argv[0]);
            return 1;
        }
    }

    Token tokens[MAX_TOKENS];
    int ntok = lex(expr, tokens, MAX_TOKENS);
    if (ntok < 0) return 1;

    VarTable vars;
    Node *ast = parse(tokens, &vars);
    if (!ast) return 1;

    printf("Expression: %s\n\n", expr);

    if (vars.count > 0) {
        printf("Variables (compiled program argument order):\n");
        for (int i = 0; i < vars.count; i++) {
            printf("  argv[%d] -> %s\n", i + 1, vars.names[i]);
        }
    } else {
        printf("Variables: (none)\n");
    }

    printf("\nAST:\n");
    ast_print(ast);

    FILE *out = fopen(out_path, "w");
    if (!out) {
        perror("fopen");
        ast_free(ast);
        return 1;
    }
    codegen_emit(out, ast, &vars);
    fclose(out);

    printf("\nAssembly written to %s\n", out_path);
    printf("Build with:\n  gcc %s -o prog\n", out_path);
    if (vars.count > 0) {
        printf("Run with:\n  ./prog");
        for (int i = 0; i < vars.count; i++) printf(" <%s>", vars.names[i]);
        printf("\n");
    } else {
        printf("Run with:\n  ./prog\n");
    }

    ast_free(ast);
    return 0;
}
