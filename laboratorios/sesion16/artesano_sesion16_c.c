#include "api_sesion16.h"
#include <stdio.h>
#include <string.h>

int verificar_llamada(const Funcion *catalogo, int total, const char *nombre, int nargs) {

    if (catalogo == NULL || nombre == NULL || nargs < 0 || total < 0) {
        return -1;
    }

    for (int i = 0; i < total; i++) {
        if (catalogo[i].nombre != NULL &&
            strcmp(catalogo[i].nombre, nombre) == 0) {

            if (catalogo[i].aridad == nargs) {
                return 1;
            } else {
                return 0;
            }
        }
    }

    return -1;
}
