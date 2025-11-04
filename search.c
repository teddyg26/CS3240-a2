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
    printf("Hello World!\n");

    return parser("hscards-tiny.csv");
}