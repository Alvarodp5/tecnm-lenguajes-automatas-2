#include "api_sesion12.h"
#include <stdio.h>
#include <string.h>
#include <limits.h>

int ancho_de_tipo(const char *tipo) {
    if (tipo == NULL) {
        return -1;
    }

    if (strcmp(tipo, "char") == 0) return 1;
    else if (strcmp(tipo, "short") == 0) return 2;
    else if (strcmp(tipo, "int") == 0) return 4;
    else if (strcmp(tipo, "float") == 0) return 4;
    else if (strcmp(tipo, "double") == 0) return 8;
    else if (strcmp(tipo, "puntero") == 0) return 8;

    return -1;
}

int asignar_offset(Simbolo *simbolo, int cursor) {
    if (simbolo == NULL || cursor < 0) {
        return -1;
    }

    int ancho = ancho_de_tipo(simbolo->tipo);

    if (ancho == -1) {
        return -1;
    }

    if (cursor > INT_MAX - (ancho - 1)) {
        return -1;
    }

    int alineado = ((cursor + ancho - 1) / ancho) * ancho;

    if (alineado > INT_MAX - ancho) {
        return -1;
    }

    simbolo->offset = alineado;

    return alineado + ancho;
}
