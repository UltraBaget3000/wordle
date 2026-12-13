#include "game.h"

void game_check_guess(const char *answer, const char *guess, char *marks)
{
    int used[WORD_LENGTH] = {0};

    /* First reserve letters in the correct positions. */
    for (int i = 0; i < WORD_LENGTH; i++) {
        marks[i] = '.';

        if (guess[i] == answer[i]) {
            marks[i] = 'G';
            used[i] = 1;
        }
    }

    /* Then look for matches among the remaining letters. */
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (marks[i] == 'G') {
            continue;
        }

        for (int j = 0; j < WORD_LENGTH; j++) {
            if (!used[j] && guess[i] == answer[j]) {
                marks[i] = 'Y';
                used[j] = 1;
                break;
            }
        }
    }

    marks[WORD_LENGTH] = '\0';
}