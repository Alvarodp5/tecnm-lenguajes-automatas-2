#ifndef API_SESION14_H
#define API_SESION14_H

#define TABLA_MAX 16

typedef struct Tabla {
    const char *nombres[TABLA_MAX];
    int total;
} Tabla;

int declarar(Tabla *tabla, const char *nombre);
int usar(const Tabla *tabla, const char *nombre);

#endif
