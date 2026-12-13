#include <stdio.h>
#include "ui.h"

void ui_print_title(void)
{
    puts("=== Five Letters ===");
}

void ui_print_row(const char *guess, const char *marks)
{
    for (int i = 0; marks[i] != '\0'; i++) {
        printf("[%c:%c] ", guess[i], marks[i]);
    }

    putchar('\n');
}
void ui_print_rules(void)
{
    puts("Guess a five-letter word in six attempts.");
    puts("Use a word from words.txt. Uppercase and lowercase both work.");
    puts("[A:G] A is in the correct position.");
    puts("[A:Y] A belongs in a different position.");
    puts("[A:.] There is no remaining match for this A.");
}