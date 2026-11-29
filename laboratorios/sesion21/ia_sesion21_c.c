/* ia_sesion21_c.c - Fase 2: El Cientifico */
#include "api_sesion21.h"
#include <stdio.h>

void nuevo_temporal(char *dst, int cap, int *contador) {
    if (dst == NULL || contador == NULL || cap <= 0) {
        return;
    }

    snprintf(dst, (size_t)cap, "_t%d", *contador);
    *contador = *contador + 1;
}

void emitir_cuadruplo(char *dst, int cap, const char *op,
                      const char *a1, const char *a2,
                      const char *res) {
    if (dst == NULL || cap <= 0) {
        return;
    }

    const char *operador = op ? op : "_";
    const char *arg1 = a1 ? a1 : "_";
    const char *arg2 = a2 ? a2 : "_";
    const char *resultado = res ? res : "_";

    snprintf(dst, (size_t)cap, "(%s, %s, %s, %s)",
             operador, arg1, arg2, resultado);
}
