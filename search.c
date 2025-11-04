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
    while((read = getline(&line, &line_len, stdin)) != -1) {
        // End if "q" is entered.
        if(strcmp(line, "q") == 0) return 0;


    }
    free(line);
    return 0;
}