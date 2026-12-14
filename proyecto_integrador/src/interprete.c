#include "interprete.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct Variable {
    const char *name;
    long long value;
    int depth;
    struct Variable *next;
} Variable;

typedef struct {
    Variable *variables;
    const char *ruta;
    int depth;
    int failed;
    unsigned long steps;
} Runtime;

static int es(Ast *n, const char *text) {
    return strcmp(n->text, text) == 0;
}

static void diagnostico(Runtime *r, Ast *n,
                        const char *code,
                        const char *message) {
    if (!r->failed)
        printf("%s:%d:%d: error %s: %s\n",
               r->ruta, n->line, n->column,
               code, message);

    r->failed = 1;
}

static Variable *buscar(Runtime *r, const char *name) {
    for (Variable *v = r->variables; v; v = v->next)
        if (strcmp(v->name, name) == 0)
            return v;

    return NULL;
}

static void limpiar(Runtime *r, int depth) {
    while (r->variables &&
           r->variables->depth >= depth) {
        Variable *v = r->variables;
        r->variables = v->next;
        free(v);
    }
}

static long long operar(Runtime *r, Ast *n,
                        long long a, long long b) {
    long long value;

    if (es(n, "+")) {
        if (!__builtin_add_overflow(a, b, &value))
            return value;
    } else if (es(n, "-")) {
        if (!__builtin_sub_overflow(a, b, &value))
            return value;
    } else if (es(n, "*")) {
        if (!__builtin_mul_overflow(a, b, &value))
            return value;
    } else if (es(n, "/")) {
        if (b == 0) {
            diagnostico(r, n, "E04", "Division entre cero");
            return 0;
        }

        if (!(a == LLONG_MIN && b == -1))
            return a / b;

    } else if (es(n, "<")) return a < b;
    else if (es(n, ">")) return a > b;
    else if (es(n, "<=")) return a <= b;
    else if (es(n, ">=")) return a >= b;
    else if (es(n, "==")) return a == b;
    else if (es(n, "!=")) return a != b;
    else return 0;

    diagnostico(r, n, "E04", "Desbordamiento aritmetico");
    return 0;
}

static long long evaluar(Runtime *r, Ast *n) {
    if (r->failed)
        return 0;

    if (es(n, "num"))
        return strtoll(n->children[0]->text, NULL, 10);

    if (es(n, "var")) {
        Variable *v = buscar(r, n->children[0]->text);

        if (!v) {
            diagnostico(r, n->children[0],
                        "E01", "Variable no declarada");
            return 0;
        }

        return v->value;
    }

    if (es(n, "neg")) {
        long long a = evaluar(r, n->children[0]);

        if (a == LLONG_MIN) {
            diagnostico(r, n, "E04", "Desbordamiento");
            return 0;
        }

        return -a;
    }

    if (n->count == 2) {
        long long a = evaluar(r, n->children[0]);
        long long b = evaluar(r, n->children[1]);

        if (r->failed)
            return 0;

        return operar(r, n, a, b);
    }

    return 0;
}

static void ejecutar(Runtime *r, Ast *n) {
    if (r->failed)
        return;

    if (++r->steps > 1000000UL) {
        diagnostico(r, n, "E04", "Limite de ejecucion");
        return;
    }

    if (es(n, "programa") ||
        es(n, "entonces") ||
        es(n, "si_no")) {

        for (size_t i = 0; i < n->count; i++)
            ejecutar(r, n->children[i]);

        return;
    }

    if (es(n, "bloque")) {
        r->depth++;

        for (size_t i = 0; i < n->count; i++)
            ejecutar(r, n->children[i]);

        limpiar(r, r->depth);
        r->depth--;
        return;
    }

    if (es(n, "declarar")) {
        long long value = 0;

        if (n->count > 1)
            value = evaluar(r, n->children[1]);

        if (r->failed)
            return;

        Variable *v = malloc(sizeof *v);

        if (!v) {
            r->failed = 1;
            return;
        }

        v->name = n->children[0]->text;
        v->value = value;
        v->depth = r->depth;
        v->next = r->variables;
        r->variables = v;

        return;
    }

    if (es(n, "asignar")) {
        Variable *v = buscar(r, n->children[0]->text);

        if (!v) {
            diagnostico(r, n->children[0],
                        "E01", "Variable no declarada");
            return;
        }

        v->value = evaluar(r, n->children[1]);
        return;
    }

    if (es(n, "imprimir")) {
        long long value = evaluar(r, n->children[0]);

        if (!r->failed)
            printf("%lld\n", value);

        return;
    }

    if (es(n, "si")) {
        long long condicion = evaluar(r, n->children[0]);

        if (r->failed)
            return;

        if (condicion)
            ejecutar(r, n->children[1]);
        else if (n->count > 2)
            ejecutar(r, n->children[2]);

        return;
    }

    if (es(n, "mientras")) {
        while (!r->failed &&
               evaluar(r, n->children[0])) {
            ejecutar(r, n->children[1]);
        }

        return;
    }
}

int ejecutar_programa(Ast *root, const char *ruta) {
    Runtime r = {0};
    r.ruta = ruta;

    ejecutar(&r, root);
    limpiar(&r, 0);

    return r.failed ? 1 : 0;
}

static int constante(Runtime *r, Ast *n,
                     long long *value) {
    if (es(n, "num")) {
        *value = strtoll(n->children[0]->text, NULL, 10);
        return 1;
    }

    if (es(n, "neg")) {
        long long a;

        if (!constante(r, n->children[0], &a))
            return 0;

        if (a == LLONG_MIN)
            return 0;

        *value = -a;
        return 1;
    }

    if (n->count == 2 &&
        (es(n, "+") || es(n, "-") ||
         es(n, "*") || es(n, "/") ||
         es(n, "<") || es(n, ">") ||
         es(n, "<=") || es(n, ">=") ||
         es(n, "==") || es(n, "!="))) {

        long long a, b;

        if (!constante(r, n->children[0], &a))
            return 0;

        if (!constante(r, n->children[1], &b))
            return 0;

        *value = operar(r, n, a, b);
        return !r->failed;
    }

    return 0;
}

static void revisar(Runtime *r, Ast *n) {
    if (r->failed)
        return;

    if (es(n, "/") && n->count == 2) {
        long long divisor;

        if (constante(r, n->children[1], &divisor)
            && divisor == 0) {
            diagnostico(r, n, "E04", "Division entre cero");
            return;
        }
    }

    for (size_t i = 0; i < n->count; i++)
        revisar(r, n->children[i]);
}

int revisar_divisiones(Ast *root, const char *ruta) {
    Runtime r = {0};
    r.ruta = ruta;

    revisar(&r, root);

    return r.failed ? 1 : 0;
}
