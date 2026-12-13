#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <stddef.h>

#include "game.h"

#define DICTIONARY_CAPACITY 512

typedef struct {
    char words[DICTIONARY_CAPACITY][WORD_LENGTH + 1];
    size_t count;
} Dictionary;

int dictionary_load(Dictionary *dictionary, const char *path);
int dictionary_contains(const Dictionary *dictionary, const char *word);

#endif