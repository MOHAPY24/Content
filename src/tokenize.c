#define MAX_TOKENS 90000
#include "tokenize.h"

static int line_num = 1;

Token *tokenize(char* code, int *size) {
    Token *toklist = malloc(MAX_TOKENS * sizeof(Token));
    int toki = 0;
    bool incomment = false;
    char buf[256];
    int bufi = 0;

    for (int i = 0; code[i] != '\0'; i++) {
        char c = code[i];

        if (c == '\n') {
            line_num++;
            if (incomment) {
                incomment = false;
            }
            continue;
        }

        if (incomment) {
            continue;
        }

        if (c == '!' || c == '#') {
            incomment = true;
            continue;
        }

        if (isspace(c)) {
            continue;
        }

        if (c == ';') {
            toklist[toki].type = TOKEN_SEMICOLON;
            toklist[toki].value = strdup(";");
            toki++;
            continue;
        }

        if (c == '"') {
            i++;
            bufi = 0;
            while (code[i] != '\0' && code[i] != '"') {
                if (code[i] == '\\' && code[i+1] != '\0') {
                    i++;
                    switch (code[i]) {
                        case 'n': buf[bufi++] = '\n'; break;
                        case 't': buf[bufi++] = '\t'; break;
                        case '"': buf[bufi++] = '"'; break;
                        case '\\': buf[bufi++] = '\\'; break;
                        default: buf[bufi++] = code[i]; break;
                    }
                } else {
                    buf[bufi++] = code[i];
                }
                i++;
            }
            buf[bufi] = '\0';
            toklist[toki].type = TOKEN_STRING;
            toklist[toki].value = strdup(buf);
            toki++;
            continue;
        }

        if (c == '$') {
            i++;
            bufi = 0;
            while (isalnum(code[i]) || code[i] == '_') {
                buf[bufi++] = code[i];
                i++;
            }
            i--;
            buf[bufi] = '\0';
            toklist[toki].type = TOKEN_VARIABLE;
            toklist[toki].value = strdup(buf);
            toki++;
            continue;
        }

        if (isdigit(c)) {
            bufi = 0;
            while (isdigit(code[i])) {
                buf[bufi++] = code[i];
                i++;
            }
            i--;
            buf[bufi] = '\0';
            toklist[toki].type = TOKEN_NUMBER;
            toklist[toki].value = strdup(buf);
            toki++;
            continue;
        }

        if (isalpha(c) || c == '_') {
            bufi = 0;
            while (isalnum(code[i]) || code[i] == '_' || code[i] == '-') {
                buf[bufi++] = code[i];
                i++;
            }
            i--;
            buf[bufi] = '\0';

            // Check for keywords
            if (strcmp(buf, "set") == 0 || strcmp(buf, "compile") == 0 ||
                strcmp(buf, "run") == 0 || strcmp(buf, "entry") == 0 ||
                strcmp(buf, "print") == 0 || strcmp(buf, "shell") == 0) {
                toklist[toki].type = TOKEN_KEYWORD;
            } else {
                toklist[toki].type = TOKEN_IDENTIFIER;
            }
            toklist[toki].value = strdup(buf);
            toki++;
            continue;
        }

        if (c == '-') {
            bufi = 0;
            buf[bufi++] = c;
            i++;
            while (isalnum(code[i]) || code[i] == '-' || code[i] == '_') {
                buf[bufi++] = code[i];
                i++;
            }
            i--;
            buf[bufi] = '\0';
            toklist[toki].type = TOKEN_STRING;
            toklist[toki].value = strdup(buf);
            toki++;
            continue;
        }

        fprintf(stderr, "Line %d: Unknown character '%c'\n", line_num, c);
        exit(EXIT_FAILURE);
    }

    *size = toki;
    return toklist;
}

void free_tokens(Token *tokens, int size) {
    for (int i = 0; i < size; i++) {
        free(tokens[i].value);
    }
    free(tokens);
}
