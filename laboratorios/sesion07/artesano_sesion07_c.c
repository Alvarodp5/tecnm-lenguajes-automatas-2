/*
 * artesano_sesion07_c.c - Fase 1: El Artesano
 * Evaluador recursivo con deteccion de errores.
 */

#include "api_sesion07.h"
#include <stdio.h>
#include <string.h>

int evaluar(ASTNode *n, int *error) {

    int a, b;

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

    if (n->tipo == NODO_BINOP) {

        a = evaluar(n->izq, error);

        if (*error != 0) {
            return 0;
        }

        b = evaluar(n->der, error);

        if (*error != 0) {
            return 0;
        }

        switch (n->op) {

            case '+':
                return a + b;

            case '-':
                return a - b;

            case '*':
                return a * b;

            case '/':
                if (b == 0) {
                    *error = 1;
                    return 0;
                }
                return a / b;

            case '%':
                if (b == 0) {
                    *error = 1;
                    return 0;
                }
                return a % b;

            default:
                *error = 2;
                return 0;
        }
    }

    *error = 2;
    return 0;
}
