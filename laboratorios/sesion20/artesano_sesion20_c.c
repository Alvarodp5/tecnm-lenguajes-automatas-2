#include "api_sesion20.h"
#include <stdio.h>
#include <string.h>

int profundidad_de(const Ambito *actual, const char *nombre) {
    if (actual == NULL || nombre == NULL) {
        return -2;
    }

    int profundidad = 0;

    while (actual != NULL) {
        for (int i = 0; i < actual->total; i++) {
            if (actual->simbolos[i] != NULL &&
                strcmp(actual->simbolos[i], nombre) == 0) {
                return profundidad;
            }
        }

        actual = actual->padre;
        profundidad++;
    }

    return -1;
}

int contar_visibles(const Ambito *actual) {
    if (actual == NULL) {
        return -2;
    }

    const char *vistos[AMBITO_MAX * 20];
    int total_vistos = 0;

    while (actual != NULL) {
        for (int i = 0; i < actual->total; i++) {
            const char *nombre = actual->simbolos[i];

            if (nombre == NULL) {
                continue;
            }

            int repetido = 0;

            for (int j = 0; j < total_vistos; j++) {
                if (strcmp(vistos[j], nombre) == 0) {
                    repetido = 1;
                    break;
                }
            }

            if (!repetido &&
                total_vistos < AMBITO_MAX * 20) {
                vistos[total_vistos++] = nombre;
            }
        }

        actual = actual->padre;
    }

    return total_vistos;
}
