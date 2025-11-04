#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include "print_card.h"


// TODO: Take in input, either as terminal input
// or redirected input, and search for the input
// in cards.bin using index.bin. If the input is
// "q", exit.
int main(int argc, char **argv) {
    // No args pls
    // TODO: Add perror()?
    if(argc > 1) return -1;

    char *line = NULL;
    size_t line_len = 0;
    ssize_t read;
    CARD_T *card = malloc(sizeof(CARD_T));
    card->id = 4;
    card->name = "the_name";
    card->text = "the_text";
    print_card(card);
    free(card);
    do {
        // Check if using terminal input
        int terminal = isatty(0);

        // If we are using terminal input,
        // we will want a cursor ">> "
        printf(">> ");

        read = getline(&line, &line_len, stdin);
        if(read == -1) break; // End of input
        if(read == 0) continue; // No empty inputs pls

        if(read > 0 && line[read - 1] == '\n') {
            line[read - 1] = '\0'; // Null terminate the line
        }

        // If not user input, echo line
        if(terminal == 0) printf("%s\n", line);

        // End if "q" is entered.
        if(strcmp(line, "q") == 0) break;

        // TODO: Find the offset of a given card name,
        // in index.bin then print that card from card.bin
        
    } while(true);
    free(line);
    return 0;
}