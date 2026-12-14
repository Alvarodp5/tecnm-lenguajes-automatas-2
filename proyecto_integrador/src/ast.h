#ifndef AST_H
#define AST_H

#include <stddef.h>
#include <stdio.h>

typedef struct Ast {
    char *text;
    struct Ast **children;
    size_t count;
    int atom;
    int line;
    int column;
} Ast;

Ast *ast_new(const char *text, size_t length, int atom);
void ast_add(Ast *parent, Ast *child);
void ast_print(const Ast *node, FILE *out);
void ast_free(Ast *node);

#endif
