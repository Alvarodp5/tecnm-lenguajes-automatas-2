#ifndef API_SESION20_H
#define API_SESION20_H

#define AMBITO_MAX 8

typedef struct Ambito {
    const char *nombre;
    const char *simbolos[AMBITO_MAX];
    int total;
    struct Ambito *padre;
} Ambito;

int profundidad_de(const Ambito *actual, const char *nombre);
int contar_visibles(const Ambito *actual);

#endif
