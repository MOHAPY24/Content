#include "all.h"
#include "tokenize.h"
#include "parser.h"
#include "executor.h"

char *read_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *content = malloc(length + 1);
    if (!content) {
        fclose(file);
        return NULL;
    }

    fread(content, 1, length, file);
    content[length] = '\0';

    fclose(file);
    return content;
}

int main(int argc, char *argv[]) {
    int size;
    int quiet = 0;
    char *content = NULL;
    char *filepath = "ContentBuild";

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--quiet") == 0) {
            quiet = 1;
        }
        else if ((strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--path") == 0) && i + 1 < argc) {
            filepath = argv[++i];
        }
        else if (argv[i][0] != '-') {
            filepath = argv[i];
        }
        else {
            fprintf(stderr, "Usage: %s [options] [file]\n", argv[0]);
            fprintf(stderr, "Options:\n");
            fprintf(stderr, "  -q, --quiet    Suppress output\n");
            fprintf(stderr, "  -p, --path     Path to build file\n");
            return EXIT_FAILURE;
        }
    }

    content = read_file(filepath);
    if (!content) {
        perror("Unable to read build file");
        return EXIT_FAILURE;
    }

    Token *tokens = tokenize(content, &size);
    AST *ast = parse(tokens, size);
    Context *ctx = create_context(quiet);

    execute(ast, ctx);

    free_context(ctx);
    free_ast(ast);
    free_tokens(tokens, size);
    free(content);

    return EXIT_SUCCESS;
}
