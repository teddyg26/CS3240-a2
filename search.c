// TODO: Take in input, either as terminal input
// or redirected input, and search for the input
// in cards.bin using index.bin. If the input is
// "q", exit.

// Note: This will be the _main code_ for A2.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "parser.h"

int main(int argc, char **argv) {
    char *line = NULL;
    size_t line_len = 0;
    ssize_t read;
    printf(">> ");
    while((read = getline(&line, &line_len, stdin)) != -1) {
        if(read != 0) { // No empty inputs pls
            line[read - 1] = '\0'; // Null terminate the input
        }
        // End if "q" is entered.
        if(strcmp(line, "q") == 0) {
            free(line);
            return 0;
        }

        printf("%s\n", line);
        printf(">> ");
    }
    free(line);
    return 0;
}