#include "api_sesion17.h"
#include <string.h>

int diagnosticar_retorno(
    const char *tipo_funcion,
    const char *tipo_expresion,
    int rutas_totales,
    int rutas_con_return
) {
    if (!tipo_funcion || !tipo_expresion ||
        rutas_totales <= 0 ||
        rutas_con_return < 0 ||
        rutas_con_return > rutas_totales) {
        return -1;
    }

    int es_void = strcmp(tipo_funcion, "void") == 0;
    int expr_void = strcmp(tipo_expresion, "void") == 0;

    if (es_void) {
        return expr_void ? 0 : 1;
    }

    if (expr_void) {
        return 1;
    }

    int compatible =
        strcmp(tipo_funcion, tipo_expresion) == 0 ||
        (strcmp(tipo_funcion, "double") == 0 &&
         strcmp(tipo_expresion, "int") == 0);

    if (!compatible) {
        return 1;
    }

    if (rutas_con_return < rutas_totales) {
        return 2;
    }

    return 0;
}
