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