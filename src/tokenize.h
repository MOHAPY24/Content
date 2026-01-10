#pragma once
#include "all.h"

typedef enum {
    TOKEN_EOF,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_RESULT,
    TOKEN_STRING,
    TOKEN_KEYWORD,
    TOKEN_VARIABLE,
    TOKEN_SEMICOLON,
} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;

Token *tokenize(char* code, int *size);
void free_tokens(Token *tokens, int size);