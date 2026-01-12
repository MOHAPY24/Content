#include "parser.h"

#define MAX_NODES 10000
#define MAX_ARGS 64

static int pos = 0;

static Token *current(Token *tokens, int count) {
    if (pos >= count) return NULL;
    return &tokens[pos];
}

static void advance(void) {
    pos++;
}

static void expect_semicolon(Token *tokens, int count) {
    Token *tok = current(tokens, count);
    if (!tok || tok->type != TOKEN_SEMICOLON) {
        fprintf(stderr, "Expected ';' at end of statement\n");
        exit(EXIT_FAILURE);
    }
    advance();
}

static char *get_value(Token *tokens, int count) {
    Token *tok = current(tokens, count);
    if (!tok) {
        fprintf(stderr, "Unexpected end of input\n");
        exit(EXIT_FAILURE);
    }
    char *val = strdup(tok->value);
    advance();
    return val;
}

AST *parse(Token *tokens, int token_count) {
    pos = 0;
    AST *ast = malloc(sizeof(AST));
    ast->nodes = malloc(MAX_NODES * sizeof(ASTNode));
    ast->count = 0;

    while (pos < token_count) {
        Token *tok = current(tokens, token_count);
        if (!tok) break;

        if (tok->type == TOKEN_SEMICOLON) {
            advance();
            continue;
        }

        if (tok->type != TOKEN_KEYWORD) {
            fprintf(stderr, "Expected keyword, got '%s'\n", tok->value);
            exit(EXIT_FAILURE);
        }

        ASTNode *node = &ast->nodes[ast->count];
        node->args = malloc(MAX_ARGS * sizeof(char*));
        node->arg_count = 0;

        if (strcmp(tok->value, "set") == 0) {
            node->type = NODE_SET;
            advance();

            Token *var = current(tokens, token_count);
            if (!var) {
                fprintf(stderr, "Expected variable name after 'set'\n");
                exit(EXIT_FAILURE);
            }
            if (var->type == TOKEN_VARIABLE) {
                node->args[node->arg_count++] = strdup(var->value);
            } else if (var->type == TOKEN_IDENTIFIER) {
                node->args[node->arg_count++] = strdup(var->value);
            } else {
                fprintf(stderr, "Expected variable name, got '%s'\n", var->value);
                exit(EXIT_FAILURE);
            }
            advance();

            Token *val = current(tokens, token_count);
            if (!val || val->type == TOKEN_SEMICOLON) {
                fprintf(stderr, "Expected value after variable name\n");
                exit(EXIT_FAILURE);
            }
            node->args[node->arg_count++] = strdup(val->value);
            advance();

            expect_semicolon(tokens, token_count);
        }
        else if (strcmp(tok->value, "compile") == 0) {
            node->type = NODE_COMPILE;
            advance();

            while (pos < token_count) {
                Token *arg = current(tokens, token_count);
                if (!arg || arg->type == TOKEN_SEMICOLON) break;
                node->args[node->arg_count++] = strdup(arg->value);
                advance();
            }
            expect_semicolon(tokens, token_count);
        }
        else if (strcmp(tok->value, "run") == 0) {
            node->type = NODE_RUN;
            advance();

            while (pos < token_count) {
                Token *arg = current(tokens, token_count);
                if (!arg || arg->type == TOKEN_SEMICOLON) break;
                node->args[node->arg_count++] = strdup(arg->value);
                advance();
            }
            expect_semicolon(tokens, token_count);
        }
        else if (strcmp(tok->value, "print") == 0) {
            node->type = NODE_PRINT;
            advance();

            while (pos < token_count) {
                Token *arg = current(tokens, token_count);
                if (!arg || arg->type == TOKEN_SEMICOLON) break;
                node->args[node->arg_count++] = strdup(arg->value);
                advance();
            }
            expect_semicolon(tokens, token_count);
        }
        else if (strcmp(tok->value, "shell") == 0) {
            node->type = NODE_SHELL;
            advance();

            while (pos < token_count) {
                Token *arg = current(tokens, token_count);
                if (!arg || arg->type == TOKEN_SEMICOLON) break;
                node->args[node->arg_count++] = strdup(arg->value);
                advance();
            }
            expect_semicolon(tokens, token_count);
        }
        else if (strcmp(tok->value, "entry") == 0) {
            advance();
            expect_semicolon(tokens, token_count);
            continue;
        }
        else {
            fprintf(stderr, "Unknown keyword: %s\n", tok->value);
            exit(EXIT_FAILURE);
        }

        ast->count++;
    }

    return ast;
}

void free_ast(AST *ast) {
    for (int i = 0; i < ast->count; i++) {
        for (int j = 0; j < ast->nodes[i].arg_count; j++) {
            free(ast->nodes[i].args[j]);
        }
        free(ast->nodes[i].args);
    }
    free(ast->nodes);
    free(ast);
}
