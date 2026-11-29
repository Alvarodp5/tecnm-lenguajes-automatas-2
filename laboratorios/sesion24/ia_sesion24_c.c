#include "api_sesion24.h"
#include <stdio.h>

int emitir_condicion(char lineas[][64], int max,
                     const char *a, const char *b,
                     char op, const char *etiqueta) {

    if (lineas == NULL || a == NULL ||
        etiqueta == NULL || max <= 0) {
        return 0;
    }

    int cantidad = (b == NULL) ? 1 : 2;

    if (max < cantidad) {
        return 0;
    }

    const char *instruccion;

    if (op == '&') {
        instruccion = "IFFALSE";
    } else if (op == '|') {
        instruccion = "IFTRUE";
    } else {
        return 0;
    }

    snprintf(lineas[0], 64, "%s %s GOTO %s",
             instruccion, a, etiqueta);

    if (b != NULL) {
        snprintf(lineas[1], 64, "%s %s GOTO %s",
                 instruccion, b, etiqueta);
    }

    return cantidad;
}
