#include "all.h"
#include "tokenize.h"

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

    if (argc == 1) {
        content = read_file("ContentBuild");
    }
    else if (argc == 2 && strcmp(argv[1], "-q") == 0 || strcmp(argv[1], "--quiet") == 0) {
        quiet = 1;
    }
    else if (argc == 3 && strcmp(argv[1], "-p") == 0 || strcmp(argv[1], "--path") == 0) {
        content = read_file(argv[2]);
    }
    else {
        fprintf(stderr, "Usage:\n");
        fprintf(stderr, "  %s\n", argv[0]);
        fprintf(stderr, "  %s -q\n", argv[0]);
        fprintf(stderr, "  %s -p <path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (!content) {
        perror("Unable to read build file");
        return EXIT_FAILURE;
    }

    Token *tokens = tokenize(content, &size);
    // for (int i = 0; i < size; i++) {
    //     printf("%s\n", tokens[i].value);
    // }

    free(tokens);
    free(content);
    return EXIT_SUCCESS;
}
