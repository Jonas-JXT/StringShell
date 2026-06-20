#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/command.h"
#include "../include/history.h"

struct command command_table[] = {
    {"echo", cmd_echo, "prints text back"},
    {"help", cmd_help, "lists all commands"},
    {"exit", cmd_exit, "exits the shell"},
    {"upper", cmd_upper, "capitalizes whole string"},
    {"lower", cmd_lower, "lowers whole string"},
    {"reverse", cmd_reverse, "reverses whole string"},
    {"count", cmd_count, "counts the number of characters and words"},
    {"trim", cmd_trim, "strips leading/trailing spaces"},
};

void dispatch(char **token, int *count){
    int size = sizeof(command_table) / sizeof(command_table[0]);

    for(int i=0; i<size; i++){
        if(strcmp(command_table[i].name, token[0]) == 0){
            command_table[i].handler(token, count);
            return;
        }
    }
    printf("Unknown command: %s\n",token[0]);
}

void cmd_echo(char **token, int *count){
    (void)count;
    int i = 1;
    if (token[1] != NULL){
        while (token[i] != NULL){
            printf("%s ", token[i]);
            i++;
        }
        printf("\n");
    } else {
        printf("Error with command\n");
        printf("e.g. echo hello world\n");
    }
}

void cmd_help(char **token, int *count){
    (void)count;
    if (strcmp(token[0], "help") == 0){
    int size = sizeof(command_table) / sizeof(command_table[0]);

    for(int j=0; j<size; j++){
        printf("Function: %s, Description: %s\n", command_table[j].name, command_table[j].description);
    }
}
}

void cmd_exit(char **token, int *count){
    (void)count;
    if (strcmp(token[0], "exit") == 0){
        exit(0);
    }
}

void cmd_upper(char **token, int *count){
    if (token[1] != NULL){
        for(int i=1; i<*count; i++){
            char *ptr = token[i];
            while(*ptr){
                *ptr = toupper((unsigned char)*ptr);
                ptr++;
            }
        }
        for(int i=1; i<*count; i++){
            printf("%s ", token[i]);
        }
        printf("\n");
    } else {
        printf("Error with command\n");
        printf("e.g. upper hello world\n");
    }
}

void cmd_lower(char **token, int *count){
    if (token[1] != NULL){
        for(int i=1; i<*count; i++){
            char *ptr = token[i];
            while(*ptr){
                *ptr = tolower((unsigned char)*ptr);
                ptr++;
            }
        }
        for(int i=1; i<*count; i++){
            printf("%s ", token[i]);
        }
        printf("\n");
    } else {
        printf("Error with command\n");
        printf("e.g. lower HELLO WORLD\n");
    }
}

void cmd_reverse(char **token, int *count){
    if (token[1] != NULL){
        for(int i=1; i<*count; i++){
            char *start = token[i];
            char *end = start + strlen(token[i]) - 1;
            char temp;
            
            while(start<end){
                temp = *start;
                *start = *end;
                *end = temp;

                start++;
                end--;
            }

        }
        for(int i=1; i<*count; i++){
            printf("%s ", token[i]);
            printf("\n");
        }
    } else {
        printf("Error with command\n");
        printf("e.g. reverse hello world\n");
    }
}

void cmd_count(char **token, int *count){
    if (token[1] != NULL){
        int number_char = 0;
        for(int i=1; i<*count; i++){
            char *ptr = token[i];
            while(*ptr){
                if(*ptr != ' '){
                    number_char++;
                }
                ptr++;
            }
        }
        printf("Chars: %i, words: %i\n", number_char, *count - 1);
    } else {
        printf("Error with command\n");
        printf("e.g. count hello world\n");
    }
}

void cmd_trim(char **token, int *count){
    for(int i=1; i<*count; i++){
        while (*token[i] == ' '){
            token[i]+=1;
        }
    }
    for(int i=1; i<*count; i++){
        printf("%s ", token[i]);
    }
    printf("\n");
}
