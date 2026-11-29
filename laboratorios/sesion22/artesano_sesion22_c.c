/* artesano_sesion22_c.c - Fase 1: El Artesano */
#include "api_sesion22.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    char nombre[64][16];
    int usados;
} Pool;

const char *nuevo_temporal(Pool *p, int *contador) {
    if (p == NULL || contador == NULL || p->usados >= 64) {
        return "_t?";
    }

    snprintf(p->nombre[p->usados],
             sizeof p->nombre[0], "_t%d", (*contador)++);

    return p->nombre[p->usados++];
}

static int traducir(const Nodo *raiz, char lineas[][64],
                    int max, int *usados, Pool *pool,
                    int *contador, char resultado[64]) {
    char izquierda[64];
    char derecha[64];
    const char *temporal;

    if (raiz == NULL) {
        return 0;
    }

    if (raiz->tipo == 'H') {
        snprintf(resultado, 64, "%s", raiz->valor);
        return 1;
    }

    if (raiz->tipo != 'B' || raiz->izq == NULL ||
        raiz->der == NULL) {
        return 0;
    }

    if (!traducir(raiz->izq, lineas, max, usados,
                  pool, contador, izquierda)) {
        return 0;
    }

    if (!traducir(raiz->der, lineas, max, usados,
                  pool, contador, derecha)) {
        return 0;
    }

    if (*usados >= max || pool->usados >= 64) {
        return 0;
    }

    temporal = nuevo_temporal(pool, contador);

    snprintf(lineas[*usados], 64, "%.15s = %.15s %c %.15s",
         temporal, izquierda, raiz->op, derecha);

    snprintf(resultado, 64, "%s", temporal);
    (*usados)++;

    return 1;
}

int generar_tac(const Nodo *raiz, char lineas[][64], int max) {
    Pool pool = {{{0}}, 0};
    int contador = 0;
    int usados = 0;
    char resultado[64];

    if (raiz == NULL || lineas == NULL || max <= 0) {
        return 0;
    }

    traducir(raiz, lineas, max, &usados, &pool,
             &contador, resultado);

    return usados;
}
