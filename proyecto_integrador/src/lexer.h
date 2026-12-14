#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

typedef enum {
    TOK_EOF,
    TOK_KW,
    TOK_ID,
    TOK_NUM,
    TOK_OP,
    TOK_DELIM,
    TOK_ERROR
} TokenKind;

typedef struct {
    TokenKind kind;
    const char *start;
    size_t length;
    int line;
    int column;
} Token;

typedef struct {
    const char *cursor;
    int line;
    int column;
} Lexer;

void lexer_init(Lexer *lexer, const char *source);
Token lexer_next(Lexer *lexer);
const char *token_kind_name(TokenKind kind);
int token_equals(Token token, const char *text);

#endif
