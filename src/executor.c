#include "executor.h"

#define INITIAL_VARS 32

Context *create_context(int quiet) {
    Context *ctx = malloc(sizeof(Context));
    ctx->vars = malloc(INITIAL_VARS * sizeof(Variable));
    ctx->count = 0;
    ctx->capacity = INITIAL_VARS;
    ctx->quiet = quiet;
    return ctx;
}

static void set_variable(Context *ctx, const char *name, const char *value) {
    for (int i = 0; i < ctx->count; i++) {
        if (strcmp(ctx->vars[i].name, name) == 0) {
            free(ctx->vars[i].value);
            ctx->vars[i].value = strdup(value);
            return;
        }
    }

    if (ctx->count >= ctx->capacity) {
        ctx->capacity *= 2;
        ctx->vars = realloc(ctx->vars, ctx->capacity * sizeof(Variable));
    }
    ctx->vars[ctx->count].name = strdup(name);
    ctx->vars[ctx->count].value = strdup(value);
    ctx->count++;
}

static const char *get_variable(Context *ctx, const char *name) {
    for (int i = 0; i < ctx->count; i++) {
        if (strcmp(ctx->vars[i].name, name) == 0) {
            return ctx->vars[i].value;
        }
    }
    return NULL;
}

static char *resolve_arg(Context *ctx, const char *arg) {
    const char *val = get_variable(ctx, arg);
    if (val) {
        return strdup(val);
    }
    return strdup(arg);
}

static char *build_command(Context *ctx, ASTNode *node) {
    char *cmd = malloc(4096);
    cmd[0] = '\0';

    for (int i = 0; i < node->arg_count; i++) {
        char *resolved = resolve_arg(ctx, node->args[i]);
        if (i > 0) strcat(cmd, " ");
        strcat(cmd, resolved);
        free(resolved);
    }

    return cmd;
}

static void exec_set(Context *ctx, ASTNode *node) {
    if (node->arg_count < 2) {
        fprintf(stderr, "set requires variable name and value\n");
        exit(EXIT_FAILURE);
    }
    char *value = resolve_arg(ctx, node->args[1]);
    set_variable(ctx, node->args[0], value);
    if (!ctx->quiet) {
        printf("[set] %s = %s\n", node->args[0], value);
    }
    free(value);
}

static void exec_compile(Context *ctx, ASTNode *node) {
    char *cmd = build_command(ctx, node);
    if (!ctx->quiet) {
        printf("[compile] %s\n", cmd);
    }
    int ret = system(cmd);
    free(cmd);
    if (ret != 0) {
        fprintf(stderr, "Compilation failed with code %d\n", ret);
        exit(EXIT_FAILURE);
    }
}

static void exec_run(Context *ctx, ASTNode *node) {
    char *cmd = build_command(ctx, node);
    if (!ctx->quiet) {
        printf("[run] %s\n", cmd);
    }
    int ret = system(cmd);
    free(cmd);
    if (ret != 0) {
        fprintf(stderr, "Command failed with code %d\n", ret);
        exit(EXIT_FAILURE);
    }
}

static void exec_print(Context *ctx, ASTNode *node) {
    for (int i = 0; i < node->arg_count; i++) {
        char *resolved = resolve_arg(ctx, node->args[i]);
        if (i > 0) printf(" ");
        printf("%s", resolved);
        free(resolved);
    }
    printf("\n");
}

static void exec_shell(Context *ctx, ASTNode *node) {
    char *cmd = build_command(ctx, node);
    if (!ctx->quiet) {
        printf("[shell] %s\n", cmd);
    }
    int ret = system(cmd);
    free(cmd);
    if (ret != 0 && !ctx->quiet) {
        fprintf(stderr, "Shell command returned %d\n", ret);
    }
}

void execute(AST *ast, Context *ctx) {
    for (int i = 0; i < ast->count; i++) {
        ASTNode *node = &ast->nodes[i];
        switch (node->type) {
            case NODE_SET:     exec_set(ctx, node); break;
            case NODE_COMPILE: exec_compile(ctx, node); break;
            case NODE_RUN:     exec_run(ctx, node); break;
            case NODE_PRINT:   exec_print(ctx, node); break;
            case NODE_SHELL:   exec_shell(ctx, node); break;
        }
    }
}

void free_context(Context *ctx) {
    for (int i = 0; i < ctx->count; i++) {
        free(ctx->vars[i].name);
        free(ctx->vars[i].value);
    }
    free(ctx->vars);
    free(ctx);
}
