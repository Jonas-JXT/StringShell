#ifndef COMMAND_H
#define COMMAND_H

struct command{
    char name[16];
    void (*handler) (char**, int *count);
    char description[64];
};

void dispatch(char **token, int *count);

void cmd_echo(char **token, int *count);

void cmd_help(char **token, int *count);

void cmd_exit(char **token, int *count);

void cmd_upper(char **token, int *count);

void cmd_lower(char **token, int *count);

void cmd_reverse(char **token, int *count);

void cmd_count(char **token, int *count);

void cmd_trim(char **token, int *count);

#endif