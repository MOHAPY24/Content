#pragma once
#include "all.h"
#include "tokenize.h"

typedef enum {
    NODE_SET,
    NODE_COMPILE,
    NODE_RUN,
    NODE_PRINT,
    NODE_SHELL,
} NodeType;

typedef struct {
    NodeType type;
    char **args;
    int arg_count;
} ASTNode;

typedef struct {
    ASTNode *nodes;
    int count;
} AST;

AST *parse(Token *tokens, int token_count);
void free_ast(AST *ast);
