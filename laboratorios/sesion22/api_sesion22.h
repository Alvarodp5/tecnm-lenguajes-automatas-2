/* api_sesion22.h - contrato de la Sesion 22 */
#ifndef API_SESION22_H
#define API_SESION22_H

typedef struct Nodo {
    char tipo;
    char op;
    char valor[16];
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;

int generar_tac(const Nodo *raiz, char lineas[][64], int max);

#endif /* API_SESION22_H */
