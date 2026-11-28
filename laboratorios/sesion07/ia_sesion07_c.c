/*
 * ia_sesion07_c.c - Fase 2: El Cientifico
 * Evaluador recursivo con deteccion de errores.
 */

#include "api_sesion07.h"
#include <stddef.h>

int evaluar(ASTNode *n, int *error) {

    int izquierdo, derecho;

    if (*error != 0) {
        return 0;
    }

    if (n == NULL) {
        *error = 2;
        return 0;
    }

    if (n->tipo == NODO_NUM) {
        return n->valor;
    }

    if (n->tipo != NODO_BINOP) {
        *error = 2;
        return 0;
    }

    izquierdo = evaluar(n->izq, error);

    if (*error != 0) {
        return 0;
    }

    derecho = evaluar(n->der, error);

    if (*error != 0) {
        return 0;
    }

    switch (n->op) {

        case '+':
            return izquierdo + derecho;

        case '-':
            return izquierdo - derecho;

        case '*':
            return izquierdo * derecho;

        case '/':
            if (derecho == 0) {
                *error = 1;
                return 0;
            }
            return izquierdo / derecho;

        case '%':
            if (derecho == 0) {
                *error = 1;
                return 0;
            }
            return izquierdo % derecho;

        default:
            *error = 2;
            return 0;
    }
}
