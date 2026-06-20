#ifndef HISTORY_H
#define HISTORY_H

struct history {
    int count;
    char **commands;
};

void history_add(struct history *h, const char *line);

void history_print(const struct history *h);

void history_free(struct history *h);

#endif