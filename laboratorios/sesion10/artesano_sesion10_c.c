
#include "api_sesion10.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    const char *s;
    int error;
} Parser;

static void saltar(Parser *p) {
    while (*p->s == ' ') p->s++;
}

long expr(Parser *p);

long primaria(Parser *p) {
    saltar(p);

    if (*p->s == '(') {
        p->s++;
        long v = expr(p);
        saltar(p);

        if (*p->s == ')') {
            p->s++;
        } else {
            p->error = 2;
        }

        return v;
    }

    if (isdigit((unsigned char)*p->s)) {
        long v = 0;

        while (isdigit((unsigned char)*p->s)) {
            v = v * 10 + (*p->s - '0');
            p->s++;
        }

        return v;
    }

    p->error = 2;
    return 0;
}

long termino(Parser *p) {
    long v = primaria(p);

    while (p->error == 0) {
        saltar(p);

        char op = *p->s;

        if (op != '*' && op != '/') break;

        p->s++;
        long b = primaria(p);

        if (p->error != 0) break;

        if (op == '*') {
            v *= b;
        } else {
            if (b == 0) {
                p->error = 1;
                return 0;
            }
            v /= b;
        }
    }

    return v;
}

long expr(Parser *p) {
    long v = termino(p);

    while (p->error == 0) {
        saltar(p);

        char op = *p->s;

        if (op != '+' && op != '-') break;

        p->s++;
        long b = termino(p);

        if (p->error != 0) break;

        if (op == '+') {
            v += b;
        } else {
            v -= b;
        }
    }

    return v;
}

long evaluar_expresion(const char *fuente, int *error) {
    static int sin_error;

    if (error == NULL) error = &sin_error;

    *error = 0;

    if (fuente == NULL) {
        *error = 2;
        return 0;
    }

    Parser p = {fuente, 0};

    long v = expr(&p);

    saltar(&p);

    if (p.error == 0 && *p.s != '\0') {
        p.error = 2;
    }

    *error = p.error;

    return p.error != 0 ? 0 : v;
}
