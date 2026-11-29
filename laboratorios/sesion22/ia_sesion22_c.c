/* ia_sesion22_c.c - Fase 2: El Cientifico */
#include "api_sesion22.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    char nombre[64][16];
    int usados;
} PoolIA;

static const char *crear_temporal(PoolIA *pool, int *contador) {
    if (pool == NULL || contador == NULL || pool->usados >= 64) {
        return "_t?";
    }

    snprintf(pool->nombre[pool->usados],
             sizeof pool->nombre[0], "_t%d", *contador);

    (*contador)++;

    return pool->nombre[pool->usados++];
}

static int generar_recursivo(const Nodo *nodo, char lineas[][64],
                             int max, int *total, PoolIA *pool,
                             int *contador, char salida[64]) {
    char izq[64];
    char der[64];
    const char *temp;

    if (nodo == NULL) {
        return 0;
    }

    if (nodo->tipo == 'H') {
        snprintf(salida, 64, "%s", nodo->valor);
        return 1;
    }

    if (nodo->tipo != 'B' || nodo->izq == NULL ||
        nodo->der == NULL) {
        return 0;
    }

    if (!generar_recursivo(nodo->izq, lineas, max, total,
                           pool, contador, izq)) {
        return 0;
    }

    if (!generar_recursivo(nodo->der, lineas, max, total,
                           pool, contador, der)) {
        return 0;
    }

    if (*total >= max || pool->usados >= 64) {
        return 0;
    }

    temp = crear_temporal(pool, contador);

    snprintf(lineas[*total], 64, "%.15s = %.15s %c %.15s",
         temp, izq, nodo->op, der);

    snprintf(salida, 64, "%s", temp);

    (*total)++;

    return 1;
}

int generar_tac(const Nodo *raiz, char lineas[][64], int max) {
    PoolIA pool = {{{0}}, 0};
    int contador = 0;
    int total = 0;
    char resultado[64];

    if (raiz == NULL || lineas == NULL || max <= 0) {
        return 0;
    }

    generar_recursivo(raiz, lineas, max, &total,
                      &pool, &contador, resultado);

    return total;
}
