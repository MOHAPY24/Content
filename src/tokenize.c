#define MAX_TOKENS 90000
#include "tokenize.h"


Token *tokenize(char* code, int *size){
    Token *toklist = malloc(MAX_TOKENS * sizeof(Token));
    int toki = 0;
    bool incomment = false;
    int in_shell = 0;
    char buf[256];
    int bufi = 0;
    for(int i = 0; code[i] != '\0'; i++){
        char c = code[i];
        if(toki > 0 && strcmp(toklist[toki - 1].value, ";") != 0 && c == '\n'){
            fprintf(stderr, "No semi-colon at the end of line.\n");
            exit(EXIT_FAILURE);
        }
        if(!incomment){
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

                if(strcmp(buf, "entry") == 0){
                    for(int s = 0; s < toki; s++){
                        if(strcmp(toklist[s].value, "entry") == 0){
                            fprintf(stderr, "Already initlised build, repeated 'entry'\n");
                            exit(EXIT_FAILURE);
                        }
                    }
                    toklist[toki].type = TOKEN_KEYWORD;
                    toklist[toki].value = strdup(buf);
                    for(int z = 0; z < sizeof(buf); z++){
                        buf[z] = '\0';
                    }
                    bufi = 0;
                    toki++;
                    continue;
                }

                if(strcmp(buf, "set") == 0){
                    toklist[toki].type = TOKEN_KEYWORD;
                    toklist[toki].value = strdup(buf);
                    toki++;
                    
                    for(int z = 0; z < sizeof(buf); z++){
                        buf[z] = '\0';
                    }
                    bufi = 0;
                    
                    i++;
                    while(isspace(code[i])) i++;
                    i--;
                    
                    i++;
                    while(isspace(code[i])) i++;
                    while(isalnum(code[i]) || code[i] == '_'){
                        buf[bufi] = code[i];
                        bufi++;
                        i++;
                    }
                    i--;
                    buf[bufi] = '\0';
                    
                    toklist[toki].type = TOKEN_IDENTIFIER;
                    toklist[toki].value = strdup(buf);
                    toki++;
                
                    for(int z = 0; z < sizeof(buf); z++){
                        buf[z] = '\0';
                    }
                    bufi = 0;
                    
                    i++;
                    while(isspace(code[i])) i++;
                    i--;
                    
                    i++;
                    while(isspace(code[i])) i++;
                    while(isalnum(code[i])){
                        buf[bufi] = code[i];
                        bufi++;
                        i++;
                    }
                    i--;
                    buf[bufi] = '\0';
                    
                    if(strcmp(buf, "to") != 0){
                        fprintf(stderr, "Expected 'to' keyword after set variable name\n");
                        exit(EXIT_FAILURE);
                    }
                    
                    toklist[toki].type = TOKEN_KEYWORD;
                    toklist[toki].value = strdup(buf);
                    toki++;
                    for(int z = 0; z < sizeof(buf); z++){
                        buf[z] = '\0';
                    }
                    bufi = 0;
                    
                    i++;
                    while(isspace(code[i])) i++;
                    i--;
                    
                    i++;
                    while(isspace(code[i])) i++;
                    while(isalnum(code[i]) || code[i] == '_' || code[i] == '.'){
                        buf[bufi] = code[i];
                        bufi++;
                        i++;
                    }
                    i--;
                    buf[bufi] = '\0';
                    
                    toklist[toki].type = TOKEN_RESULT;
                    toklist[toki].value = strdup(buf);
                    toki++;
                    
                    for(int z = 0; z < sizeof(buf); z++){
                        buf[z] = '\0';
                    }
                    bufi = 0;
                    
                    continue;
                }

                else{
                    fprintf(stderr, "Invalid syntax!\n");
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
            else if(c == '#'){
                incomment = true;
                continue;
            }
            else{
                if(in_shell == 1){
                    continue;
                }
                else{
                    printf("%c", c);
                    fprintf(stderr, "Unkown token :(\n");
                    exit(EXIT_FAILURE);
                }
            }
        }

        if(incomment == true && c == '\n'){
            incomment = false;
            continue;
        }

        else {
            continue;
        }
            
    }
    *size = toki;
    return toklist;
}