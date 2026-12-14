#ifndef TAC_H
#define TAC_H

#include "ast.h"

int generar_tac(const Ast *root);
int generar_tac_archivo(const Ast *root, FILE *out);

#endif
