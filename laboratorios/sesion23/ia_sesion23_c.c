/* Fase 2: El Cientifico */
#include "api_sesion23.h"
#include <stdio.h>

void nueva_etiqueta(char *dst, int cap, int *contador) {
    if (dst == NULL || cap <= 0) {
        return;
    }

    dst[0] = '\0';

    if (contador == NULL || *contador < 0) {
        return;
    }

    int actual = *contador;
    snprintf(dst, (size_t)cap, "L%d", actual);
    *contador = actual + 1;
}

void emitir_flujo(char *dst, int cap, const char *etiqueta, int es_salto) {
    if (dst == NULL || cap <= 0) {
        return;
    }

    dst[0] = '\0';

    if (etiqueta == NULL) {
        return;
    }

    const char *prefijo = es_salto ? "GOTO " : "";
    const char *sufijo = es_salto ? "" : ":";

    snprintf(dst, (size_t)cap, "%s%.20s%s",
             prefijo, etiqueta, sufijo);
}
