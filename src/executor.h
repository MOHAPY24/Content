#pragma once
#include "all.h"
#include "parser.h"

typedef struct {
    char *name;
    char *value;
} Variable;

typedef struct {
    Variable *vars;
    int count;
    int capacity;
    int quiet;
} Context;

Context *create_context(int quiet);
void execute(AST *ast, Context *ctx);
void free_context(Context *ctx);
