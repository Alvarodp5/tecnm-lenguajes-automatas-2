/* artesano_sesion19_c.c - Fase 1: El Artesano */
#include "api_sesion19.h"
#include <stdio.h>
#include <string.h>

static int ancho_tipo(const char *tipo) {
    if (tipo == NULL) return -1;

    if (strcmp(tipo, "char") == 0) return 1;
    if (strcmp(tipo, "short") == 0) return 2;
    if (strcmp(tipo, "int") == 0) return 4;
    if (strcmp(tipo, "float") == 0) return 4;
    if (strcmp(tipo, "double") == 0) return 8;

    return -1;
}

int offset_campo(const Campo *campos, int total, const char *nombre) {
    int offset = 0;

    if (campos == NULL || nombre == NULL || total < 0)
        return -1;

    for (int i = 0; i < total; i++) {
        int ancho = ancho_tipo(campos[i].tipo);

        if (ancho < 0 || campos[i].nombre == NULL)
            return -1;

        int resto = offset % ancho;
        if (resto != 0)
            offset += ancho - resto;

        if (strcmp(campos[i].nombre, nombre) == 0)
            return offset;

        offset += ancho;
    }

    return -1;
}

int tamano_struct(const Campo *campos, int total) {
    int offset = 0;
    int alineacion_maxima = 1;

    if (total < 0 || (total > 0 && campos == NULL))
        return -1;

    for (int i = 0; i < total; i++) {
        int ancho = ancho_tipo(campos[i].tipo);

        if (ancho < 0)
            return -1;

        int resto = offset % ancho;
        if (resto != 0)
            offset += ancho - resto;

        offset += ancho;

        if (ancho > alineacion_maxima)
            alineacion_maxima = ancho;
    }

    int resto = offset % alineacion_maxima;
    if (resto != 0)
        offset += alineacion_maxima - resto;

    return offset;
}
