#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include "card.h"

int searchcompar(const void *a, const void *b);

// TODO: Take in input, either as terminal input
// or redirected input, and search for the input
// in cards.bin using index.bin. If the input is
// "q", exit.
int main(int argc, char **argv) {
    // No args pls
    // TODO: Add perror()?
    if(argc > 1) return -1;

    // TODO: Add perror()?
    FILE *index_bin = fopen("index.bin", "rb");
    if(index_bin == NULL) return 5;
    
    /*
     *  TODO: Create indices for searching through with
     *  binary search. Then use offset values from found index
     *  to extract data from cards.bin into a CARD_T.
     *  Finally, print that CARD_T.  
     */

    // Generate our indices for finding cards in cards.bin
    INDEX_T **indices = NULL;
    size_t indices_len = 0;
    size_t name_len = 0;
    char namebuf[51] = {0}; // Ensure this is null terminated
    while((fread(&name_len, 4, 1, index_bin)) != 0) {
        // Note: Error checking could be added here
        // to catch bad allocations.

        // Grow indices by 1
        indices = realloc(indices, sizeof(INDEX_T*) * (indices_len + 1));

        // Create new index from read data
        indices[indices_len] = malloc(sizeof(INDEX_T));

        fread(namebuf, name_len, 1, index_bin);
        namebuf[name_len] = '\0';
        indices[indices_len]->name = strdup(namebuf);
        fread(&(indices[indices_len]->offset), 8, 1, index_bin);

        indices_len++;
    }

    // TODO: Remove (For debugging)
    // for(int i = 0; i < indices_len; i++) {
    //     printf("index: [%s], [%jd]\n", indices[i]->name, (__intmax_t)indices[i]->offset);
    // }

    FILE *cards_bin = fopen("cards.bin", "rb");
    if(cards_bin == NULL) return 5;

    char *input = NULL;
    size_t input_len = 0;
    ssize_t input_read;
    do {
        // Check if using terminal input
        int terminal = isatty(0);

        // If we are using terminal input,
        // we will want a cursor ">> "
        printf(">> ");

        input_read = getline(&input, &input_len, stdin);
        if(input_read == -1) break; // End of input
        if(input_read == 0) continue; // No empty inputs pls

        if(input_read > 0 && input[input_read - 1] == '\n') {
            input[input_read - 1] = '\0'; // Null terminate the line
        }

        // If not user input, echo line
        if(terminal == 0) printf("%s\n", input);

        // End if "q" is entered.
        if(strcmp(input, "q") == 0) break;

        // TODO: Use indices to search for and print from card.bin
        // bsearch is going to return a pointer to INDEX_T* (INDEX_T**),
        // so we need to dereference.
        INDEX_T **result = bsearch(input, indices, indices_len, sizeof(INDEX_T*), searchcompar);
        if(result == NULL) {
            printf("./search: '%s' not found!\n", input);
            continue;
        }
        INDEX_T *found = *result;

        CARD_T *card = calloc(1, sizeof(CARD_T));
        card->name = strdup(found->name);

        // Now that we have found the card we want, copy its fields
        // from cards.bin.
        // TODO: Check if this is the correct return value
        if(fseeko(cards_bin, found->offset, SEEK_SET) == -1) return 5;
        
        fread(&(card->id), 4, 1, cards_bin);
        fread(&(card->cost), 4, 1, cards_bin);
        fread(&(card->type), 4, 1, cards_bin);
        fread(&(card->class), 4, 1, cards_bin);
        fread(&(card->rarity), 4, 1, cards_bin);

        // Read text
        // This is big enough, and resets each search.
        char textbuf[200] = {0};
        size_t text_len = 0;
        fread(&text_len, 4, 1, cards_bin);
        fread(textbuf, text_len, 1, cards_bin);
        textbuf[text_len] = '\0';
        card->text = strdup(textbuf);

        fread(&(card->attack), 4, 1, cards_bin);
        fread(&(card->health), 4, 1, cards_bin);

        print_card(card);
        free_card(card); // We'll make a new one next search.
    } while(true);

    // Free our used memory
    for(int i = 0; i < indices_len; i++) {
        free_index(indices[i]);
    }
    free(indices);
    free(input);

    // Close opened files
    // TODO: Add perror()?
    if(fclose(index_bin) != 0) return 5;
    if(fclose(cards_bin) != 0) return 5;

    return EXIT_SUCCESS;
}

int searchcompar(const void *a, const void *b) {
    const char *key = a;
    // Note: bsearch will pass b in as type INDEX_T** so
    // it needs to be dereferenced.
    INDEX_T * const *element = b;
    return strcmp(key, (*element)->name);
}