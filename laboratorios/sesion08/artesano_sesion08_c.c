#include "api_sesion08.h"
#include <stdio.h>
#include <string.h>

Tipo promover(Tipo a, Tipo b) {
    if (a == TIPO_ERROR || b == TIPO_ERROR) {
        return TIPO_ERROR;
    }

    return (a > b) ? a : b;
}

int hay_perdida(Tipo destino, Tipo origen) {
    return destino < origen;
}

const char *nombre_tipo(Tipo t) {
    switch (t) {
        case TIPO_ERROR:
            return "error";
        case TIPO_CHAR:
            return "char";
        case TIPO_INT:
            return "int";
        case TIPO_FLOAT:
            return "float";
        default:
            return "desconocido";
    }
}
