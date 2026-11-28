/* artesano_sesion11_c.c - Fase 1: El Artesano */
#include "api_sesion11.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned int hash_djb2(const char *clave) {
    unsigned int hash = 5381;

    if (clave == NULL) {
        return hash;
    }

    while (*clave) {
        hash = hash * 33 + (unsigned char)*clave;
        clave++;
    }

    return hash;
}

int insertar_simbolo(Simbolo *tabla[], unsigned int cubetas,
                     const char *nombre, int tipo, int offset) {

    if (tabla == NULL || nombre == NULL || cubetas == 0) {
        return -1;
    }

    if (strlen(nombre) >= sizeof(((Simbolo *)0)->nombre)) {
        return -1;
    }

    /* Evitar nombres duplicados */
    for (unsigned int i = 0; i < cubetas; i++) {
        Simbolo *actual = tabla[i];

        while (actual != NULL) {
            if (strcmp(actual->nombre, nombre) == 0) {
                return 0;
            }
            actual = actual->sig;
        }
    }

    /* Calcular la cubeta */
    unsigned int indice = hash_djb2(nombre) % cubetas;

    /* Crear nuevo símbolo */
    Simbolo *nuevo = malloc(sizeof(Simbolo));

    if (nuevo == NULL) {
        return -1;
    }

    strcpy(nuevo->nombre, nombre);
    nuevo->tipo = tipo;
    nuevo->offset = offset;

    /* Encadenar sin perder los anteriores */
    nuevo->sig = tabla[indice];
    tabla[indice] = nuevo;

    return 1;
}
