#include "lexer.h"
#include <ctype.h>
#include <string.h>

void lexer_init(Lexer *lexer, const char *source) {
    lexer->cursor = source;
    lexer->line = 1;
    lexer->column = 1;
}

static void advance(Lexer *lexer) {
    if (*lexer->cursor == '\0')
        return;

    if (*lexer->cursor == '\n') {
        lexer->line++;
        lexer->column = 1;
    } else {
        lexer->column++;
    }

    lexer->cursor++;
}

static void skip_spaces(Lexer *lexer) {
    for (;;) {
        while (isspace((unsigned char)*lexer->cursor))
            advance(lexer);

        if (lexer->cursor[0] == '/' &&
            lexer->cursor[1] == '/') {
            while (*lexer->cursor &&
                   *lexer->cursor != '\n')
                advance(lexer);
        } else {
            break;
        }
    }
}

int token_equals(Token token, const char *text) {
    return token.length == strlen(text) &&
           memcmp(token.start, text, token.length) == 0;
}

static int is_keyword(Token token) {
    return token_equals(token, "int") ||
           token_equals(token, "if") ||
           token_equals(token, "else") ||
           token_equals(token, "while") ||
           token_equals(token, "print");
}

Token lexer_next(Lexer *lexer) {
    skip_spaces(lexer);

    Token token = {
        TOK_ERROR,
        lexer->cursor,
        0,
        lexer->line,
        lexer->column
    };

    unsigned char c = (unsigned char)*lexer->cursor;

    if (c == '\0') {
        token.kind = TOK_EOF;
        return token;
    }

    if (isalpha(c) || c == '_') {
        do {
            advance(lexer);
            c = (unsigned char)*lexer->cursor;
        } while (isalnum(c) || c == '_');

        token.length = (size_t)(lexer->cursor - token.start);
        token.kind = is_keyword(token) ? TOK_KW : TOK_ID;
        return token;
    }

    if (isdigit(c)) {
        do {
            advance(lexer);
        } while (isdigit((unsigned char)*lexer->cursor));

        token.kind = TOK_NUM;
    } else if (strchr("+-*/<>=!", c)) {
        advance(lexer);

        if ((c == '<' || c == '>' ||
             c == '=' || c == '!') &&
            *lexer->cursor == '=') {
            advance(lexer);
            token.kind = TOK_OP;
        } else {
            token.kind = c == '!' ? TOK_ERROR : TOK_OP;
        }
    } else if (strchr("(){};", c)) {
        advance(lexer);
        token.kind = TOK_DELIM;
    } else {
        advance(lexer);
        token.kind = TOK_ERROR;
    }

    token.length = (size_t)(lexer->cursor - token.start);
    return token;
}

const char *token_kind_name(TokenKind kind) {
    switch (kind) {
        case TOK_EOF:   return "EOF";
        case TOK_KW:    return "KW";
        case TOK_ID:    return "ID";
        case TOK_NUM:   return "NUM";
        case TOK_OP:    return "OP";
        case TOK_DELIM: return "DELIM";
        default:        return "ERROR";
    }
}
