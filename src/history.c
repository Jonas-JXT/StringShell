#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/history.h"

void history_add(struct history *h, const char *line){
    if (h->count < 100){
        h->commands[h->count] = strdup(line);
        if (h->commands[h->count] == NULL){
            printf("Error in allocating memory\n");
        } else {
            h->count += 1;
        }
    } else {
        printf("Reached the limit for commands\n");
    }
}

void history_print(const struct history *h){
    for(int i=0; i<h->count; i++){
        printf("%i. %s\n", i+1, h->commands[i]);
    }
}

void history_free(struct history *h){
    for(int i=0; i<h->count; i++){
        free(h->commands[i]);
    }
    free(h->commands);
}