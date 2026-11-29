/* artesano_sesion21_c.c - Fase 1: El Artesano */
#include "api_sesion21.h"
#include <stdio.h>

void nuevo_temporal(char *dst, int cap, int *contador) {
    if (dst == NULL || cap <= 0 || contador == NULL) {
        return;
    }

    snprintf(dst, (size_t)cap, "_t%d", *contador);
    (*contador)++;
}

void emitir_cuadruplo(char *dst, int cap, const char *op,
                      const char *a1, const char *a2,
                      const char *res) {
    if (dst == NULL || cap <= 0) {
        return;
    }

    snprintf(dst, (size_t)cap, "(%s, %s, %s, %s)",
             op != NULL ? op : "_",
             a1 != NULL ? a1 : "_",
             a2 != NULL ? a2 : "_",
             res != NULL ? res : "_");
}
