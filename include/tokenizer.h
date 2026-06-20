#ifndef TOKENIZER_H
#define TOKENIZER_H

char **tokenize(char *input, int *count);

void free_tokens(char **tokens);

void print_tokens(char **tokens);

#endif