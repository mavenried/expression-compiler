#include <stdio.h>

#include "codegen.h"

static void gen_node(FILE *out, const Node *n) {
    switch (n->kind) {
        case NODE_NUM:
            fprintf(out, "    movq $%ld, %%rax\n", n->num);
            fprintf(out, "    pushq %%rax\n");
            break;

        case NODE_VAR:
            fprintf(out, "    movq var_%s(%%rip), %%rax\n", n->var_name);
            fprintf(out, "    pushq %%rax\n");
            break;

        case NODE_NEG:
            gen_node(out, n->left);
            fprintf(out, "    popq %%rax\n");
            fprintf(out, "    negq %%rax\n");
            fprintf(out, "    pushq %%rax\n");
            break;

        case NODE_BINOP:
            gen_node(out, n->left);
            gen_node(out, n->right);
            fprintf(out, "    popq %%rbx\n");
            fprintf(out, "    popq %%rax\n");
            switch (n->op) {
                case OP_ADD:
                    fprintf(out, "    addq %%rbx, %%rax\n");
                    break;
                case OP_SUB:
                    fprintf(out, "    subq %%rbx, %%rax\n");
                    break;
                case OP_MUL:
                    fprintf(out, "    imulq %%rbx, %%rax\n");
                    break;
                case OP_DIV:
                    fprintf(out, "    cqto\n");
                    fprintf(out, "    idivq %%rbx\n");
                    break;
            }
            fprintf(out, "    pushq %%rax\n");
            break;
    }
}

void codegen_emit(FILE *out, const Node *root, const VarTable *vars) {
    fprintf(out, "    .section .rodata\n");
    fprintf(out, "fmt_result:\n");
    fprintf(out, "    .string \"%%ld\\n\"\n");
    if (vars->count > 0) {
        fprintf(out, "fmt_usage:\n");
        fprintf(out, "    .string \"usage: %%s");
        for (int i = 0; i < vars->count; i++) {
            fprintf(out, " <%s>", vars->names[i]);
        }
        fprintf(out, "\\n\"\n");
    }

    if (vars->count > 0) {
        fprintf(out, "\n    .bss\n");
        for (int i = 0; i < vars->count; i++) {
            fprintf(out, "    .align 8\n");
            fprintf(out, "var_%s:\n    .quad 0\n", vars->names[i]);
        }
    }

    fprintf(out, "\n    .text\n");
    fprintf(out, "    .globl main\n");
    fprintf(out, "main:\n");
    fprintf(out, "    pushq %%rbp\n");
    fprintf(out, "    movq %%rsp, %%rbp\n");

    if (vars->count > 0) {
        fprintf(out, "    cmpl $%d, %%edi\n", vars->count + 1);
        fprintf(out, "    jl .Largerror\n");
        fprintf(out, "    movq %%rsi, %%rbx\n");
        for (int i = 0; i < vars->count; i++) {
            fprintf(out, "    movq %d(%%rbx), %%rdi\n", (i + 1) * 8);
            fprintf(out, "    call atoi@PLT\n");
            fprintf(out, "    cltq\n");
            fprintf(out, "    movq %%rax, var_%s(%%rip)\n", vars->names[i]);
        }
        fprintf(out, "    jmp .Lrun\n");
        fprintf(out, ".Largerror:\n");
        fprintf(out, "    movq (%%rsi), %%rsi\n");
        fprintf(out, "    leaq fmt_usage(%%rip), %%rdi\n");
        fprintf(out, "    xorl %%eax, %%eax\n");
        fprintf(out, "    call printf@PLT\n");
        fprintf(out, "    movl $1, %%eax\n");
        fprintf(out, "    leave\n");
        fprintf(out, "    ret\n");
        fprintf(out, ".Lrun:\n");
    }

    gen_node(out, root);

    fprintf(out, "    popq %%rsi\n");
    fprintf(out, "    leaq fmt_result(%%rip), %%rdi\n");
    fprintf(out, "    xorl %%eax, %%eax\n");
    fprintf(out, "    call printf@PLT\n");

    fprintf(out, "    movl $0, %%eax\n");
    fprintf(out, "    leave\n");
    fprintf(out, "    ret\n");
}
