#include <stdio.h>
#include <string.h>

#include "game.h"
#include "ui.h"

static int normalize_guess(char *guess)
{
    if (strlen(guess) != WORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < WORD_LENGTH; i++) {
        char letter = guess[i];

        if (letter >= 'a' && letter <= 'z') {
            guess[i] = (char)(letter - 'a' + 'A');
        } else if (letter < 'A' || letter > 'Z') {
            return 0;
        }
    }

    return 1;
}

int main(void)
{
    const char answer[] = "APPLE";
    char guess[64];
    char marks[WORD_LENGTH + 1];

    ui_print_title();
    puts("Guess a five-letter English word in six attempts.");
    puts("G = correct position, Y = wrong position, . = no match");

    for (int attempt = 1; attempt <= MAX_ATTEMPTS;) {
        printf("Attempt %d/%d: ", attempt, MAX_ATTEMPTS);
        fflush(stdout);

        if (fgets(guess, sizeof guess, stdin) == NULL) {
            return 0;
        }

        char *newline = strchr(guess, '\n');

        if (newline != NULL) {
            *newline = '\0';
        } else if (!feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            puts("Enter exactly five English letters.");
            continue;
        }

        if (!normalize_guess(guess)) {
            puts("Enter exactly five English letters.");
            continue;
        }

        game_check_guess(answer, guess, marks);
        ui_print_row(guess, marks);

        if (strcmp(guess, answer) == 0) {
            printf("You won in %d attempt(s)!\n", attempt);
            return 0;
        }

        attempt++;
    }

    printf("You lost. The word was %s.\n", answer);
    return 0;
}