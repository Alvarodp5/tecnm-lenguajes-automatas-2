#include "semantica.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Symbol {
    const char *name;
    int initialized;
    int depth;
    struct Symbol *next;
} Symbol;

typedef struct {
    Symbol *symbols;
    const char *path;
    int depth;
    int errors;
} Context;

static Symbol *lookup(Context *ctx, const char *name) {
    for (Symbol *s = ctx->symbols; s; s = s->next) {
        if (strcmp(s->name, name) == 0)
            return s;
    }

    return NULL;
}

static void diagnostic(Context *ctx, const Ast *id,
                       const char *code, const char *message) {
    if (ctx->errors >= 20)
        return;

    printf("%s:%d:%d: error %s: %s '%s'\n",
           ctx->path,
           id->line,
           id->column,
           code,
           message,
           id->text);

    ctx->errors++;
}

static void remove_scope(Context *ctx) {
    while (ctx->symbols &&
           ctx->symbols->depth == ctx->depth) {
        Symbol *old = ctx->symbols;
        ctx->symbols = old->next;
        free(old);
    }
}


typedef struct {
    Symbol *symbol;
    int before;
    int after;
} State;

static State *snapshot(Context *ctx, size_t *count) {
    *count = 0;

    for (Symbol *s = ctx->symbols; s; s = s->next)
        (*count)++;

    State *states = calloc(*count ? *count : 1,
                           sizeof *states);

    if (!states)
        exit(1);

    size_t i = 0;

    for (Symbol *s = ctx->symbols; s; s = s->next) {
        states[i].symbol = s;
        states[i].before = s->initialized;
        i++;
    }

    return states;
}

static void visit(Context *ctx, const Ast *n) {
    if (!n || n->atom)
        return;


    if (strcmp(n->text, "si") == 0) {
        visit(ctx, n->children[0]);

        size_t count;
        State *states = snapshot(ctx, &count);

        visit(ctx, n->children[1]);

        for (size_t i = 0; i < count; i++) {
            states[i].after =
                states[i].symbol->initialized;

            states[i].symbol->initialized =
                states[i].before;
        }

        if (n->count > 2)
            visit(ctx, n->children[2]);

        for (size_t i = 0; i < count; i++) {
            states[i].symbol->initialized =
                states[i].after &&
                states[i].symbol->initialized;
        }

        free(states);
        return;
    }

    if (strcmp(n->text, "mientras") == 0) {
        visit(ctx, n->children[0]);

        size_t count;
        State *states = snapshot(ctx, &count);

        visit(ctx, n->children[1]);

        for (size_t i = 0; i < count; i++) {
            states[i].symbol->initialized =
                states[i].before;
        }

        free(states);
        return;
    }

    if (strcmp(n->text, "bloque") == 0) {
        ctx->depth++;

        for (size_t i = 0; i < n->count; i++)
            visit(ctx, n->children[i]);

        remove_scope(ctx);
        ctx->depth--;
        return;
    }

    if (strcmp(n->text, "declarar") == 0) {
        const Ast *id = n->children[0];
        Symbol *old = lookup(ctx, id->text);

        if (old && old->depth == ctx->depth) {
            diagnostic(ctx, id, "E02", "Redeclaracion");
            return;
        }

        Symbol *s = malloc(sizeof *s);

        if (!s) {
            fprintf(stderr, "Memoria insuficiente\n");
            exit(1);
        }

        s->name = id->text;
        s->initialized = 0;
        s->depth = ctx->depth;
        s->next = ctx->symbols;
        ctx->symbols = s;

        if (n->count > 1) {
            visit(ctx, n->children[1]);
            s->initialized = 1;
        }

        return;
    }

    if (strcmp(n->text, "asignar") == 0) {
        const Ast *id = n->children[0];
        Symbol *s = lookup(ctx, id->text);

        visit(ctx, n->children[1]);

        if (!s) {
            diagnostic(ctx, id, "E01",
                       "Variable no declarada");
        } else {
            s->initialized = 1;
        }

        return;
    }

    if (strcmp(n->text, "var") == 0) {
        const Ast *id = n->children[0];
        Symbol *s = lookup(ctx, id->text);

        if (!s) {
            diagnostic(ctx, id, "E01",
                       "Variable no declarada");
        } else if (!s->initialized) {
            diagnostic(ctx, id, "E01",
                       "Variable sin inicializar");
        }

        return;
    }

    for (size_t i = 0; i < n->count; i++)
        visit(ctx, n->children[i]);
}

int revisar_semantica(const Ast *root, const char *path) {
    Context ctx = {NULL, path, 0, 0};

    visit(&ctx, root);
    remove_scope(&ctx);

    return ctx.errors ? 1 : 0;
}
