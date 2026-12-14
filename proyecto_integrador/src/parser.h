#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"

typedef struct {
    Lexer lexer;
    Token current;
    const char *path;
    int failed;
    int errors;
} Parser;

void parser_init(Parser *p, const char *source,
                 const char *path);

Ast *parser_program(Parser *p);

#endif
