#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/tokenizer.h"
#include "../include/command.h"
#include "../include/history.h"

int main(void){
    char user_input[100];
    char *result;
    char **token;
    struct history history_command = {.count = 0, .commands = malloc(100 * sizeof(char*))};
    
    while (true){
        int count = 0;
        printf("shell> ");
        result = fgets(user_input, sizeof(user_input), stdin);
        user_input[strcspn(user_input, "\n")] = '\0'; 

        if(result == NULL || token[0] == NULL){
            break;
        }else{
            token = tokenize(user_input, &count);
            history_add(&history_command, user_input);
            if (strcmp(token[0],"viewhistory") == 0){
                history_print(&history_command);
            } else{
                dispatch(token, &count);
            }
        }
        
        free_tokens(token);
    }
    history_free(&history_command);
    return 0;
}