#include "api_sesion17.h"
#include <stdio.h>
#include <string.h>

int diagnosticar_retorno(
    const char *tipo_funcion,
    const char *tipo_expresion,
    int rutas_totales,
    int rutas_con_return
) {
    if (tipo_funcion == NULL || tipo_expresion == NULL ||
        rutas_totales <= 0 || rutas_con_return < 0 ||
        rutas_con_return > rutas_totales) {
        return -1;
    }

    if (strcmp(tipo_funcion, "void") == 0) {
        return strcmp(tipo_expresion, "void") == 0 ? 0 : 1;
    }

    if (strcmp(tipo_expresion, "void") == 0) {
        return 1;
    }

    if (strcmp(tipo_funcion, tipo_expresion) == 0) {
        if (rutas_con_return < rutas_totales) {
            return 2;
        }
        return 0;
    }

    if (strcmp(tipo_funcion, "double") == 0 &&
        strcmp(tipo_expresion, "int") == 0) {
        if (rutas_con_return < rutas_totales) {
            return 2;
        }
        return 0;
    }

    return 1;
}
