#include "api_sesion24.h"
#include <stdio.h>
#include <string.h>

int emitir_condicion(char lineas[][64], int max,
                     const char *a, const char *b,
                     char op, const char *etiqueta) {

    if (lineas == NULL || max <= 0 ||
        a == NULL || etiqueta == NULL) {
        return 0;
    }

    int cantidad = (b == NULL) ? 1 : 2;

    if (max < cantidad || (op != '&' && op != '|')) {
        return 0;
    }

    const char *salto = (op == '&') ? "IFFALSE" : "IFTRUE";

    snprintf(lineas[0], 64, "%s %s GOTO %s",
             salto, a, etiqueta);

    if (b != NULL) {
        snprintf(lineas[1], 64, "%s %s GOTO %s",
                 salto, b, etiqueta);
    }

    return cantidad;
}
