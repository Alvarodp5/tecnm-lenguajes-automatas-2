#include "parser.h"
#include <stdio.h>
#include <string.h>

static Ast *expression(Parser *p);
static Ast *statement(Parser *p);

static Ast *node(const char *name) {
    return ast_new(name, strlen(name), 0);
}

static Ast *atom(Token t) {
    Ast *result = ast_new(t.start, t.length, 1);
    result->line = t.line;
    result->column = t.column;
    return result;
}

static void next(Parser *p) {
    p->current = lexer_next(&p->lexer);
}

static void error(Parser *p, const char *message) {
    if (!p->failed && p->errors < 20) {
        p->errors++;
        printf("%s:%d:%d: error S01: %s\n",
               p->path,
               p->current.line,
               p->current.column,
               message);
    }
    p->failed = 1;
}

static int accept(Parser *p, const char *text) {
    if (!p->failed && token_equals(p->current, text)) {
        next(p);
        return 1;
    }
    return 0;
}

static void expect(Parser *p, const char *text) {
    if (!accept(p, text))
        error(p, text);
}

static Ast *identifier(Parser *p) {
    if (p->current.kind != TOK_ID) {
        error(p, "Se esperaba identificador");
        return node("error");
    }

    Ast *result = atom(p->current);
    next(p);
    return result;
}

static Ast *primary(Parser *p) {
    if (p->current.kind == TOK_NUM) {
        Ast *result = node("num");
        ast_add(result, atom(p->current));
        next(p);
        return result;
    }

    if (p->current.kind == TOK_ID) {
        Ast *result = node("var");
        ast_add(result, identifier(p));
        return result;
    }

    if (accept(p, "(")) {
        Ast *result = expression(p);
        expect(p, ")");
        return result;
    }

    error(p, "Se esperaba una expresion");
    return node("error");
}

static Ast *unary(Parser *p) {
    if (accept(p, "+"))
        return primary(p);

    if (accept(p, "-")) {
        Ast *result = node("neg");
        ast_add(result, primary(p));
        return result;
    }

    return primary(p);
}

static Ast *binary(Token op, Ast *left, Ast *right) {
    Ast *result = ast_new(op.start, op.length, 0);
    result->line = op.line;
    result->column = op.column;
    ast_add(result, left);
    ast_add(result, right);
    return result;
}

static Ast *product(Parser *p) {
    Ast *left = unary(p);

    while (!p->failed &&
           (token_equals(p->current, "*") ||
            token_equals(p->current, "/"))) {
        Token op = p->current;
        next(p);
        Ast *right = unary(p);
        left = binary(op, left, right);
    }

    return left;
}

static Ast *sum(Parser *p) {
    Ast *left = product(p);

    while (!p->failed &&
           (token_equals(p->current, "+") ||
            token_equals(p->current, "-"))) {
        Token op = p->current;
        next(p);
        Ast *right = product(p);
        left = binary(op, left, right);
    }

    return left;
}

static int comparison(Token t) {
    return token_equals(t, "<") ||
           token_equals(t, ">") ||
           token_equals(t, "<=") ||
           token_equals(t, ">=") ||
           token_equals(t, "==") ||
           token_equals(t, "!=");
}

static Ast *expression(Parser *p) {
    Ast *left = sum(p);

    if (!p->failed && comparison(p->current)) {
        Token op = p->current;
        next(p);
        Ast *right = sum(p);
        left = binary(op, left, right);
    }

    return left;
}


static void recover(Parser *p, int inside_block) {
    while (p->current.kind != TOK_EOF &&
           !token_equals(p->current, ";") &&
           !token_equals(p->current, "}")) {
        next(p);
    }

    if (token_equals(p->current, ";"))
        next(p);
    else if (!inside_block &&
             token_equals(p->current, "}"))
        next(p);

    p->failed = 0;
}

static Ast *block(Parser *p) {
    Ast *result = node("bloque");

    expect(p, "{");

    if (p->failed)
        return result;

    while (p->current.kind != TOK_EOF &&
           !token_equals(p->current, "}") &&
           p->errors < 20) {

        Ast *child = statement(p);

        if (p->failed) {
            ast_free(child);
            recover(p, 1);
        } else {
            ast_add(result, child);
        }
    }

    expect(p, "}");
    return result;
}

static Ast *statement(Parser *p) {
    if (accept(p, "int")) {
        Ast *result = node("declarar");

        ast_add(result, identifier(p));

        if (accept(p, "="))
            ast_add(result, expression(p));

        expect(p, ";");
        return result;
    }

    if (p->current.kind == TOK_ID) {
        Ast *result = node("asignar");

        ast_add(result, identifier(p));
        expect(p, "=");
        ast_add(result, expression(p));
        expect(p, ";");

        return result;
    }

    if (accept(p, "print")) {
        Ast *result = node("imprimir");

        expect(p, "(");
        ast_add(result, expression(p));
        expect(p, ")");
        expect(p, ";");

        return result;
    }

    if (accept(p, "if")) {
        Ast *result = node("si");

        expect(p, "(");
        ast_add(result, expression(p));
        expect(p, ")");

        Ast *yes = node("entonces");
        ast_add(yes, block(p));
        ast_add(result, yes);

        if (accept(p, "else")) {
            Ast *no = node("si_no");
            ast_add(no, block(p));
            ast_add(result, no);
        }

        return result;
    }

    if (accept(p, "while")) {
        Ast *result = node("mientras");

        expect(p, "(");
        ast_add(result, expression(p));
        expect(p, ")");
        ast_add(result, block(p));

        return result;
    }

    if (token_equals(p->current, "{"))
        return block(p);

    error(p, "Sentencia invalida");
    return node("error");
}

void parser_init(Parser *p, const char *source,
                 const char *path) {
    lexer_init(&p->lexer, source);
    p->path = path;
    p->failed = 0;
    p->errors = 0;
    next(p);
}


Ast *parser_program(Parser *p) {
    Ast *root = node("programa");

    while (p->current.kind != TOK_EOF &&
           p->errors < 20) {

        Ast *child = statement(p);

        if (p->failed) {
            ast_free(child);
            recover(p, 0);
        } else {
            ast_add(root, child);
        }
    }

    p->failed = p->errors > 0;
    return root;
}
