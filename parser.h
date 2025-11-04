#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>
// #include "card.h"        // For CARD_T definition
#include "my_strsep.h"   // For my_strsep prototype if needed by tests

/*
 * Return values for dupe_check()
 */
#define DUPE     -1
#define NO_DUPE  -2

/*
 * Terminal formatting macros
 */
#define BOLD   "\e[1m"
#define ITALIC "\e[3m"
#define END    "\e[0m"

/*
 * Enum limits
 */
#define NUM_TYPES     4
#define NUM_CLASSES   12
#define NUM_RARITIES  5

/*
 * Global card storage
 * (Defined in parser.c)
 */
// extern CARD_T **cards;
// extern size_t total_cards;

/*
 * Function prototypes
 */
int parser(char *filename);

int dupe_check(unsigned id, char *name);
char *fix_text(char *text);
// void free_card(CARD_T *card);
// CARD_T *parse_card(char *line);
// void print_card(CARD_T *card);

int sortcompar(const void *a, const void *b);
int dupecompar(const void *a, const void *b);

char *rstrsep(char **stringp, const char *delim);
char *my_strsep(char **stringp, const char *delim);
// void enum_factory(char *str, CARD_T *to_add, int enum_type);

#endif // PARSER_H
