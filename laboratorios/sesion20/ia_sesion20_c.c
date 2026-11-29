#include "api_sesion20.h"
#include <string.h>

int profundidad_de(const Ambito *actual, const char *nombre) {
    if (actual == NULL || nombre == NULL) {
        return -2;
    }

    int nivel = 0;

    while (actual != NULL) {
        for (int i = 0; i < actual->total; i++) {
            if (actual->simbolos[i] != NULL &&
                strcmp(actual->simbolos[i], nombre) == 0) {
                return nivel;
            }
        }

        actual = actual->padre;
        nivel++;
    }

    return -1;
}

int contar_visibles(const Ambito *actual) {
    if (actual == NULL) {
        return -2;
    }

    const char *nombres[AMBITO_MAX * 20];
    int cantidad = 0;

    while (actual != NULL) {
        for (int i = 0; i < actual->total; i++) {
            const char *nombre = actual->simbolos[i];

            if (nombre == NULL) {
                continue;
            }

            int existe = 0;

            for (int j = 0; j < cantidad; j++) {
                if (strcmp(nombres[j], nombre) == 0) {
                    existe = 1;
                    break;
                }
            }

            if (!existe && cantidad < AMBITO_MAX * 20) {
                nombres[cantidad++] = nombre;
            }
        }

        actual = actual->padre;
    }

    return cantidad;
}
