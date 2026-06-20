#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char **tokenize(char *input, int *count){
    char **token_array = malloc(10 * sizeof(char *));

    if (token_array == NULL){
        printf("Error in allocating memory\n");
        return NULL;
    }

    char *token = strtok(input, " ");

    while (token != NULL){
        if (*count < 10) {
            token_array[*count] = token;
            (*count)++;
            token = strtok(NULL, " ");
        } else {
            printf("Truncated, enter a shorter command\n");
            break;
        }
    }
    token_array[*count] = NULL;

    return token_array;
}

void free_tokens(char **tokens){
    free(tokens);
}

void print_tokens(char **tokens){
    int i = 0;
    while(tokens[i] != NULL){
        printf("Token %i: %s\n", i, tokens[i]);
        i++;
    }
}