#include "ast.h"
#include <stdlib.h>
#include <string.h>

static void *checked(void *ptr) {
    if (!ptr) {
        fprintf(stderr, "Memoria insuficiente\n");
        exit(1);
    }
    return ptr;
}

Ast *ast_new(const char *text, size_t length, int atom) {
    Ast *node = checked(calloc(1, sizeof *node));

    node->text = checked(malloc(length + 1));
    memcpy(node->text, text, length);
    node->text[length] = '\0';
    node->atom = atom;

    return node;
}

void ast_add(Ast *parent, Ast *child) {
    parent->children = checked(realloc(
        parent->children,
        (parent->count + 1) * sizeof *parent->children
    ));

    parent->children[parent->count++] = child;
}

void ast_print(const Ast *node, FILE *out) {
    if (node->atom) {
        fputs(node->text, out);
        return;
    }

    fprintf(out, "(%s", node->text);

    for (size_t i = 0; i < node->count; i++) {
        fputc(' ', out);
        ast_print(node->children[i], out);
    }

    fputc(')', out);
}

void ast_free(Ast *node) {
    if (!node)
        return;

    for (size_t i = 0; i < node->count; i++)
        ast_free(node->children[i]);

    free(node->children);
    free(node->text);
    free(node);
}
