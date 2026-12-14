#ifndef INTERPRETE_H
#define INTERPRETE_H

#include "ast.h"

int ejecutar_programa(Ast *root, const char *ruta);
int revisar_divisiones(Ast *root, const char *ruta);

#endif
