#include "tac.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdarg.h>

typedef struct {
    char texto[64];
    int constante;
    long long valor;
} Operando;

typedef struct Simbolo {
    const char *nombre;
    char alias[64];
    struct Simbolo *sig;
} Simbolo;

typedef struct {
    unsigned temporal;
    unsigned etiqueta;
    unsigned variable;
    Simbolo *tabla;
    char **lineas;
    size_t cantidad;
    size_t capacidad;
} Generador;


static void emitir(Generador *g, const char *fmt, ...) {
    char buffer[256];
    va_list args;

    va_start(args, fmt);
    vsnprintf(buffer, sizeof buffer, fmt, args);
    va_end(args);

    if (g->cantidad == g->capacidad) {
        g->capacidad = g->capacidad
                     ? g->capacidad * 2 : 32;

        char **nuevo = realloc(
            g->lineas,
            g->capacidad * sizeof *nuevo
        );

        if (!nuevo) exit(1);
        g->lineas = nuevo;
    }

    char *linea = malloc(strlen(buffer) + 1);
    if (!linea) exit(1);

    strcpy(linea, buffer);
    g->lineas[g->cantidad++] = linea;
}

static int usa_temporal(const char *linea,
                        const char *nombre) {
    size_t longitud = strlen(nombre);
    const char *p = linea;

    while ((p = strstr(p, nombre)) != NULL) {
        char siguiente = p[longitud];

        int inicio = p == linea ||
                     p[-1] == ' ' ||
                     p[-1] == '-';

        int fin = siguiente == '\0' ||
                  siguiente == ' ' ||
                  siguiente == '\n';

        if (inicio && fin)
            return 1;

        p += longitud;
    }

    return 0;
}

static void optimizar(Generador *g) {
    for (size_t i = g->cantidad; i > 0; i--) {
        size_t k = i - 1;
        char *linea = g->lineas[k];

        if (!linea) continue;

        char nombre[64];
        unsigned numero;
        int fin = 0;

        if (sscanf(linea, "_t%u = %n",
                   &numero, &fin) != 1 || !fin)
            continue;

        snprintf(nombre, sizeof nombre,
                 "_t%u", numero);

        if (strstr(linea, " / "))
            continue;

        int usada = 0;

        for (size_t j = k + 1;
             j < g->cantidad; j++) {

            if (g->lineas[j] &&
                usa_temporal(g->lineas[j], nombre)) {
                usada = 1;
                break;
            }
        }

        if (!usada) {
            free(g->lineas[k]);
            g->lineas[k] = NULL;
        }
    }
}

static int es(const Ast *n, const char *s) {
    return strcmp(n->text, s) == 0;
}

static Operando numero(long long n) {
    Operando r = {0};
    r.constante = 1;
    r.valor = n;
    snprintf(r.texto, sizeof r.texto, "%lld", n);
    return r;
}

static Operando temporal(Generador *g) {
    Operando r = {0};
    snprintf(r.texto, sizeof r.texto,
             "_t%u", g->temporal++);
    return r;
}

static int calcular(const char *op, long long a,
                    long long b, long long *r) {
    if (!strcmp(op, "+"))
        return !__builtin_add_overflow(a, b, r);
    if (!strcmp(op, "-"))
        return !__builtin_sub_overflow(a, b, r);
    if (!strcmp(op, "*"))
        return !__builtin_mul_overflow(a, b, r);
    if (!strcmp(op, "/")) {
        if (!b || (a == LLONG_MIN && b == -1))
            return 0;
        *r = a / b;
    } else if (!strcmp(op, "<")) *r = a < b;
    else if (!strcmp(op, ">")) *r = a > b;
    else if (!strcmp(op, "<=")) *r = a <= b;
    else if (!strcmp(op, ">=")) *r = a >= b;
    else if (!strcmp(op, "==")) *r = a == b;
    else if (!strcmp(op, "!=")) *r = a != b;
    else return 0;
    return 1;
}

static const char *buscar(Generador *g,
                          const char *nombre) {
    for (Simbolo *s = g->tabla; s; s = s->sig)
        if (!strcmp(s->nombre, nombre))
            return s->alias;
    return nombre;
}

static const char *declarar(Generador *g,
                            const char *nombre) {
    Simbolo *s = malloc(sizeof *s);
    if (!s) exit(1);

    s->nombre = nombre;

    if (strcmp(buscar(g, nombre), nombre) ||
        strlen(nombre) >= sizeof s->alias ||
        !strncmp(nombre, "_t", 2)) {
        snprintf(s->alias, sizeof s->alias,
                 "_v%u@local", g->variable++);
    } else {
        int existe = 0;
        for (Simbolo *p = g->tabla; p; p = p->sig)
            if (!strcmp(p->nombre, nombre))
                existe = 1;

        if (existe)
            snprintf(s->alias, sizeof s->alias,
                     "_v%u@local", g->variable++);
        else
            snprintf(s->alias, sizeof s->alias,
                     "%s", nombre);
    }

    s->sig = g->tabla;
    g->tabla = s;
    return s->alias;
}

static void limpiar(Generador *g, Simbolo *limite) {
    while (g->tabla != limite) {
        Simbolo *s = g->tabla;
        g->tabla = s->sig;
        free(s);
    }
}

static Operando expresion(Generador *g, const Ast *n) {
    if (es(n, "num"))
        return numero(strtoll(n->children[0]->text,
                             NULL, 10));

    if (es(n, "var")) {
        Operando r = {0};
        snprintf(r.texto, sizeof r.texto, "%s",
                 buscar(g, n->children[0]->text));
        return r;
    }

    if (es(n, "neg")) {
        Operando a = expresion(g, n->children[0]);

        if (a.constante && a.valor != LLONG_MIN)
            return numero(-a.valor);

        Operando r = temporal(g);
        emitir(g, "%s = -%s\n", r.texto, a.texto);
        return r;
    }

    Operando a = expresion(g, n->children[0]);
    Operando b = expresion(g, n->children[1]);
    long long valor;

    if (a.constante && b.constante &&
        calcular(n->text, a.valor, b.valor, &valor))
        return numero(valor);

    if (es(n, "*") &&
        ((a.constante && a.valor == 0) ||
         (b.constante && b.valor == 0)))
        return numero(0);

    Operando r = temporal(g);
    emitir(g, "%s = %s %s %s\n",
           r.texto, a.texto, n->text, b.texto);
    return r;
}

static void sentencia(Generador *g, const Ast *n) {
    if (es(n, "programa") || es(n, "bloque") ||
        es(n, "entonces") || es(n, "si_no")) {

        Simbolo *limite = g->tabla;

        for (size_t i = 0; i < n->count; i++)
            sentencia(g, n->children[i]);

        if (es(n, "bloque"))
            limpiar(g, limite);
        return;
    }

    if (es(n, "declarar")) {
        Operando a = numero(0);

        if (n->count > 1)
            a = expresion(g, n->children[1]);

        const char *nombre =
            declarar(g, n->children[0]->text);

        emitir(g, "%s = %s\n", nombre, a.texto);
        return;
    }

    if (es(n, "asignar")) {
        Operando a = expresion(g, n->children[1]);

        emitir(g, "%s = %s\n",
               buscar(g, n->children[0]->text),
               a.texto);
        return;
    }

    if (es(n, "imprimir")) {
        Operando a = expresion(g, n->children[0]);
        emitir(g, "print %s\n", a.texto);
        return;
    }

    if (es(n, "si")) {
        unsigned falso = ++g->etiqueta;
        unsigned fin = n->count > 2
                       ? ++g->etiqueta : falso;

        Operando a = expresion(g, n->children[0]);

        emitir(g, "ifFalso %s goto L%u\n",
               a.texto, falso);

        sentencia(g, n->children[1]);

        if (n->count > 2) {
            emitir(g, "goto L%u\n", fin);
            emitir(g, "L%u:\n", falso);
            sentencia(g, n->children[2]);
        }

        emitir(g, "L%u:\n", fin);
        return;
    }

    if (es(n, "mientras")) {
        unsigned inicio = ++g->etiqueta;
        unsigned fin = ++g->etiqueta;

        emitir(g, "L%u:\n", inicio);

        Operando a = expresion(g, n->children[0]);

        emitir(g, "ifFalso %s goto L%u\n",
               a.texto, fin);

        sentencia(g, n->children[1]);

        emitir(g, "goto L%u\n", inicio);
        emitir(g, "L%u:\n", fin);
    }
}

int generar_tac_archivo(const Ast *root, FILE *out) {
    Generador g = {0};
    sentencia(&g, root);
    optimizar(&g);

    for (size_t i = 0; i < g.cantidad; i++) {
        if (g.lineas[i]) {
            fputs(g.lineas[i], out);
            free(g.lineas[i]);
        }
    }

    free(g.lineas);
    limpiar(&g, NULL);
    return 0;
}

int generar_tac(const Ast *root) {
    return generar_tac_archivo(root, stdout);
}
