#include <stdio.h>
#include <string.h>

#include "dictionary.h"

int dictionary_contains(const Dictionary *dictionary, const char *word)
{
    for (size_t i = 0; i < dictionary->count; i++) {
        if (strcmp(dictionary->words[i], word) == 0) {
            return 1;
        }
    }

    return 0;
}

int dictionary_load(Dictionary *dictionary, const char *path)
{
    dictionary->count = 0;

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    char line[64];

    while (fgets(line, sizeof line, file) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(file)) {
            int ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF) {
            }
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';

        if (strlen(line) != WORD_LENGTH) {
            continue;
        }

        size_t i = 0;
        for (; i < WORD_LENGTH; i++) {
            if (line[i] >= 'a' && line[i] <= 'z') {
                line[i] = (char)(line[i] - 'a' + 'A');
            }
            if (line[i] < 'A' || line[i] > 'Z') {
                break;
            }
        }

        if (i != WORD_LENGTH || dictionary_contains(dictionary, line)) {
            continue;
        }

        if (dictionary->count == DICTIONARY_CAPACITY) {
            fclose(file);
            return 0;
        }

        strcpy(dictionary->words[dictionary->count], line);
        dictionary->count++;
    }

    int loaded = !ferror(file) && dictionary->count > 0;
    fclose(file);
    return loaded;
}