#define MAX_TOKENS 90000
#include "tokenize.h"


Token *tokenize(char* code, int *size){
    Token *toklist = malloc(MAX_TOKENS * sizeof(Token));
    int toki = 0;
    int in_shell = 0;
    char buf[256];
    int bufi = 0;
    for(int i = 0; code[i] != '\0'; i++){
        char c = code[i];
        if(isalpha(c) && in_shell == 0){
            buf[bufi] = c;
            bufi ++;
            i++;
            while(isalnum(code[i])){
                buf[bufi] = code[i];
                bufi++;
                i++;
            }
            i--;
            buf[bufi] = '\0';

            if(strcmp(buf, "enter") == 0){
                toklist[toki].type = TOKEN_KEYWORD;
                toklist[toki].value = strdup(buf);
                for(int z = 0; z < sizeof(buf); z++){
                    buf[z] = '\0';
                }
                bufi = 0;
                toki++;
                continue;
            }

            else{
                perror("Invalid syntax!");
                exit(EXIT_FAILURE);
            }

        }
        
        else if(isdigit(c) && in_shell == 0){
            buf[bufi] = c;
            bufi++;
            i++;
            while(isdigit(code[i])){
                buf[bufi] = code[i];
                i++;
            }
            i--;
            toklist[toki].type = TOKEN_NUMBER;
            toklist[toki].value = strdup(buf);
            for(int z = 0; z < sizeof(buf); z++){
                    buf[z] = '\0';
            }
            bufi = 0;
            toki++;

        }



        else if(c == ';' && in_shell == 0){
            toklist[toki].type = TOKEN_IDENTIFIER;
            toklist[toki].value = strdup(";");
            toki++;

        }
        else if(isspace(c) && in_shell == 0){
            continue;
        }
        else{
            if(in_shell == 1){
                continue;
            }
            else{
                printf("%c", c);
                perror("Unkown token :(");
                exit(EXIT_FAILURE);
            }
        }

    }
    *size = toki;
    return toklist;
}