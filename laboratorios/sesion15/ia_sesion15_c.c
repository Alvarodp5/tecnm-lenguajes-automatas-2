#include "api_sesion15.h"
#include <stdlib.h>

Ambito *push_ambito(Ambito *actual, const char *nombre) {

    if (actual == NULL || nombre == NULL) {
        return NULL;
    }

    Ambito *nuevo = (Ambito *)malloc(sizeof(Ambito));

    if (nuevo == NULL) {
        return NULL;
    }

    nuevo->nombre = nombre;
    nuevo->padre = actual;

    return nuevo;
}

Ambito *pop_ambito(Ambito *actual) {

    if (actual == NULL) {
        return NULL;
    }

    if (actual->padre == NULL) {
        return NULL;
    }

    Ambito *padre = actual->padre;

    free(actual);

    return padre;
}
