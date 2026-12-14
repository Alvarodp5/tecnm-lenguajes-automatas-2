#include "compilador.h"
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "semantica.h"
#include "interprete.h"
#include "tac.h"
#include "codegen.h"
#include "ejecutor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_source(const char *path) {
    FILE *file = fopen(path, "rb");

    if (!file)
        return NULL;

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }

    long length = ftell(file);

    if (length < 0) {
        fclose(file);
        return NULL;
    }

    rewind(file);

    char *source = malloc((size_t)length + 1);

    if (!source) {
        fclose(file);
        return NULL;
    }

    size_t count = fread(source, 1, (size_t)length, file);

    if (ferror(file)) {
        free(source);
        fclose(file);
        return NULL;
    }

    source[count] = '\0';

    fclose(file);
    return source;
}

static int show_tokens(const char *source,
                       const char *path) {
    Lexer lexer;
    lexer_init(&lexer, source);

    for (;;) {
        Token token = lexer_next(&lexer);

        if (token.kind == TOK_ERROR) {
            printf("%s:%d:%d: error S01: caracter invalido\n",
                   path, token.line, token.column);
            return 1;
        }

        if (token.kind == TOK_EOF) {
            printf("%d:%d EOF\n", token.line, token.column);
            break;
        }

        printf("%d:%d %s %.*s\n",
               token.line,
               token.column,
               token_kind_name(token.kind),
               (int)token.length,
               token.start);
    }

    return 0;
}

int compilar(const char *ruta, const char *modo) {
    char *source = read_source(ruta);

    if (!source) {
        fprintf(stderr, "No se pudo leer %s\n", ruta);
        return 1;
    }

    int result = 0;

    if (strcmp(modo, "--tokens") == 0) {
        result = show_tokens(source, ruta);
    } else if (strcmp(modo, "--ast") == 0 ||
               strcmp(modo, "--check") == 0 ||
               strcmp(modo, "--run") == 0 ||
               strcmp(modo, "--tac") == 0 ||
               strcmp(modo, "--asm") == 0) {
        Parser parser;

        parser_init(&parser, source, ruta);

        Ast *root = parser_program(&parser);

        if (parser.failed) {
            result = 1;
        } else if (strcmp(modo, "--ast") == 0) {
            ast_print(root, stdout);
            putchar('\n');
        }

        if (!parser.failed &&
            (strcmp(modo, "--check") == 0 ||
             strcmp(modo, "--run") == 0 ||
             strcmp(modo, "--tac") == 0 ||
             strcmp(modo, "--asm") == 0)) {

            result = revisar_semantica(root, ruta);

            if (result == 0)
                result = revisar_divisiones(root, ruta);

            if (result == 0 &&
                strcmp(modo, "--run") == 0)
                result = ejecutar_nativo(root);

            if (result == 0 &&
                strcmp(modo, "--tac") == 0)
                result = generar_tac(root);

            if (result == 0 &&
                strcmp(modo, "--asm") == 0)
                result = generar_asm(root);
        }

        ast_free(root);
    } else {
        fprintf(stderr,
                "Modo %s pendiente de siguientes hitos\n",
                modo);
        result = 1;
    }

    free(source);
    return result;
}
