#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "dictionary.h"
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
    Dictionary dictionary;

    if (!dictionary_load(&dictionary, "words.txt")) {
        fputs("Could not load words.txt. Use 1 to 512 unique five-letter words "
              "and run the game from its project folder.\n", stderr);
        return 1;
    }

    srand((unsigned)time(NULL));
    const char *answer = dictionary.words[(size_t)rand() % dictionary.count];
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

        if (!dictionary_contains(&dictionary, guess)) {
            puts("That word is not in words.txt. Try again.");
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