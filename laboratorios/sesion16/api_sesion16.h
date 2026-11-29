#ifndef API_SESION16_H
#define API_SESION16_H

typedef struct Funcion {
    const char *nombre;
    int aridad;
} Funcion;

int verificar_llamada(const Funcion *catalogo, int total, const char *nombre, int nargs);

#endif
