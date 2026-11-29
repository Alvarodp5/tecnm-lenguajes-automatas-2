/* artesano_sesion18_c.c - Fase 1: El Artesano */
#include "api_sesion18.h"
#include <string.h>
#include <limits.h>

long bytes_arreglo(const char *tipo, int elementos) {
    long ancho;

    if (tipo == NULL || elementos < 0) {
        return -1;
    }

    if (strcmp(tipo, "char") == 0) {
        ancho = sizeof(char);
    } else if (strcmp(tipo, "short") == 0) {
        ancho = sizeof(short);
    } else if (strcmp(tipo, "int") == 0) {
        ancho = sizeof(int);
    } else if (strcmp(tipo, "float") == 0) {
        ancho = sizeof(float);
    } else if (strcmp(tipo, "double") == 0) {
        ancho = sizeof(double);
    } else if (strcmp(tipo, "puntero") == 0) {
        ancho = sizeof(void *);
    } else {
        return -1;
    }

    if (elementos == 0) {
        return 0;
    }

    if ((long)elementos > LONG_MAX / ancho) {
        return -1;
    }

    return ancho * elementos;
}

int indice_en_rango(int indice, int elementos) {
    if (elementos <= 0) {
        return 0;
    }

    return indice >= 0 && indice < elementos;
}
