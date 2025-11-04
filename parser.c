#include <search.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stddef.h>
#include <string.h>
#include <sys/types.h>
#include <assert.h>
#include "card.h"
#include "my_strsep.h"

/*
 * I've left these definitions in from the
 * solution program. You don't have to
 * use them, but the `dupe_check()` function
 * unit test expects certain values to be
 * returned for certain situations!
 */
#define DUPE -1
#define NO_DUPE -2

/*
 * These are the special strings you need to
 * print in order for the text in the terminal
 * to be bold, italic or normal (end)
 */
#define BOLD "\e[1m"
#define ITALIC "\e[3m"
#define END "\e[0m"

// The amounts of the different enums
#define NUM_TYPES 4
#define NUM_CLASSES 12
#define NUM_RARITIES 5


/*
 * You will have to implement all of these functions
 * as they are specifically unit tested by Mimir
 */
int dupe_check(unsigned, char*);
char *fix_text(char*);
void free_card(CARD_T*);
void free_index(INDEX_T *index);
CARD_T *parse_card(char*);
void print_card(CARD_T*);
int sortcompar(const void *a, const void *b);
int dupecompar(const void *a, const void *b);
char *rstrsep(char **stringp, const char *delim);
void enum_factory(char *str, CARD_T *to_add, int enum_type);
char *my_strsep(char**, const char*);

/*
 * We'll make these global again, to make
 * things a bit easier
 */
// TODO: Initialize **WITH** sentinel value
CARD_T **cards = NULL;
size_t total_cards = 0;
INDEX_T **indices = NULL;

/*
 *	Take a .csv file name as a string and parse the
 *	file into an array of CARD_T* (CARD_T**). The return
 *	value of parser is an array of CARD_T* if file is valid
 */
int main(int argc, char **argv) {
	//		 1. Open the file
	//       2. Read lines from the file...
	//          a. for each line, `parse_card()`
    //          b. add the card to the array
	//       3. Free the cards
	//       4. Write 2 bin files
	//			a. Write cards.bin
	//			b. Write index.bin
	//       5. Clean up!

	// Needs 1 input.
	// TODO: Add perror()?
	if(argc != 2) return -1;

	// 1. Open the file
	FILE *fp = fopen(argv[1], "r");
	if(fp == NULL) {
		perror("File failed to open");
		return 5;
	}

	// 2. Read lines from the file...
	char *lp = NULL; // (lineptr) getline() will malloc this
	size_t ls = 0; // (linesize) getline() will change this
	getline(&lp, &ls, fp); // First line will be a definition of the entries
	//int ncharread = 0;
	while(getline(&lp, &ls, fp) != -1) {
		// TODO: Prune this if unneeded
		//ncharread = ls / sizeof(char);
		// 2a. for each line, 'parse_card()'
		CARD_T *card = parse_card(lp);
		if(card != NULL) {
			// Add the card to the array
			cards = realloc(cards, sizeof(CARD_T*) * (total_cards + 1));
			if(cards == NULL) {
				free_card(card);
				free(lp);
				fclose(fp);
				perror("Failed to realloc memory");
				return 1; // Memory allocation failure
			}
			cards[total_cards] = card;
			total_cards++;
		}
	}

	// 3. Close the file
	free(lp);
	if(fclose(fp) != 0) return 5; // File failed to close

	// 4. Write the 2 bin files
	// Note: The 2 files will be the cards and their
	// respective indices. index.bin will be read
	// to find a card in cards.bin. index.bin will be
	// sorted while cards.bin will not. In effect,
	// that means that we are creating a hashmap of sorts.

	// 4a. Write cards.bin (we want this unsorted)
	FILE *cards_bin = fopen("cards.bin", "w");
	FILE *index_bin = fopen("index.bin", "w");
	// TODO: Add perror()?
	if(cards_bin == NULL) return 5;
	
	// Write each part of the binary for each card
	off_t offset = 0;
	indices = malloc(sizeof(INDEX_T*) * total_cards);
	for(int i = 0; i < total_cards; i++) {
		size_t name_len = strlen(cards[i]->name);

		// We will also initialize all of the
		// indices here.
		INDEX_T *index = calloc(1, sizeof(INDEX_T));
		index->name = strdup(cards[i]->name);
		index->offset = offset;
		indices[i] = index;

		// NOTE: This is a little ugly since
		// all of the enums are 4 bytes.
		// Oh well!

		size_t text_len = strlen(cards[i]->text);

		// 4 bytes for id
		offset += fwrite(&cards[i]->id, 4, 1, cards_bin);
		// 4 bytes for cost
		offset += fwrite(&cards[i]->cost, 4, 1, cards_bin);
		// 4 bytes for type
		offset += fwrite(&cards[i]->type, 4, 1, cards_bin);
		// 4 bytes for class
		offset += fwrite(&cards[i]->class, 4, 1, cards_bin);
		// 4 bytes for rarity
		offset += fwrite(&cards[i]->rarity, 4, 1, cards_bin);
		// 4 bytes for text_len
		offset += fwrite(&text_len, 4, 1, cards_bin);
		// text_len bytes for text
		offset += fwrite(cards[i]->text, text_len, 1, cards_bin);
		// 4 bytes for attack
		offset += fwrite(&cards[i]->attack, 4, 1, cards_bin);
		// 4 bytes for health
		offset += fwrite(&cards[i]->health, 4, 1, cards_bin);
	}

	

	// 3b. Write index.bin (we want this sorted)
	// TODO: Sort the array for index.bin?
	qsort(indices, total_cards, sizeof(INDEX_T*), sortcompar);
	

	for(int i = 0; i < total_cards; i++) {
		size_t name_len = strlen(indices[i]->name);

		// 4 bytes for name_len
		fwrite(&name_len, 4, 1, index_bin);
		// name_len bytes for name
		fwrite(indices[i]->name, name_len, 1, index_bin);
		// 8 bytes for the offset of card in cards.bin
		fwrite(&indices[i]->offset, 8, 1, index_bin);
	}

	// TODO: Add perror()?
	if(fclose(cards_bin) != 0) return 5;
	// TODO: Add perror()?
	if(fclose(index_bin) != 0) return 5;

	// Clean up!
	for(int i = 0; i < total_cards; i++) {
		free_card(cards[i]);
		free_index(indices[i]);
	}
	free(cards);
	free(indices);
	return 0;
}

/*
 * This function has to return 1 of 3 possible values:
 *     1. NO_DUPE (-2) if the `name` is not found
 *        in the `cards` array
 *     2. DUPE (-1) if the `name` _is_ found in
 *        the `cards` array and the `id` is greater
 *        than the found card's id (keep the lowest one)
 *     3. The last case is when the incoming card has
 *        a lower id than the one that's already in
 *        the array. When that happens, return the
 *        index of the card so it may be removed...
 */
// TODO: Make unit tests for this pls...
int dupe_check(unsigned id, char *name) {
	CARD_T *key = calloc(1, sizeof(CARD_T));
	key->id = id;
	key->name = strdup(name);
	CARD_T **query = lfind(key, cards, &total_cards, sizeof(CARD_T*), dupecompar);
	
	if(query == NULL) {
		free(key->name);
		free(key);
		return NO_DUPE; // No dupe found!
	}
	if(id > (*query)->id) {
		free(key->name);
		free(key);
		return DUPE; // Dupe found but not wanted
	}
	// The dupe was found and has a higher id,
	// so figure out its index and return that
	int index = -1;
	for(int i = 0; i < total_cards; i++) {
		if(cards[i] == *query) {
			index = i;
			break;
		}
	}
	free(key->name);
	free(key);
	assert(index != -1);
	return index;
}

// Note: Is this good verbiage??

// Cut a needle from a haystack into a key using a jig.
// Searches for needle in haystack, then sets the found
// needle (key) to the jig and manages memory accordingly
// Note: Needle searching is NOT case sensitive.
int keycutter(char **haystackp, const char *needle, const char *jig) {
	// Protect from undefined behavior
	if(!haystackp || !*haystackp || !needle || !*needle || !jig) return -1;
	
	char *base = *haystackp; // The start of alloced memory for realloc usage
	char *key = base; // Pointer to search from
	size_t needle_len = strlen(needle);
	size_t jig_len = strlen(jig);
	size_t cur_len = strlen(base);

	// Find all occurrences		
	while((key = strcasestr(key, needle)) != NULL) {
		// Figure out offsets & tail length
		// for memory allocation
		size_t offset = (size_t)(key - base); // bytes from start to found needle
		char *tail_start = key + needle_len; // bytes after needle
		size_t tail_len = strlen(tail_start); // length of tail (not including '\0')
		ptrdiff_t delta = (ptrdiff_t)jig_len - (ptrdiff_t)needle_len;

		if(delta > 0) {
			// Need to grow the haystack by delta bytes (+ room for '\0')
			size_t new_total_len = cur_len + (size_t)delta;
			base = realloc(base, new_total_len + 1);
			if(!base) return -1; // Failed to realloc

			// realloc probably moved memory, so adjust our pointers
			*haystackp = base;
			key = base + offset;
			tail_start = key + needle_len;
		}

		// SHIFT the tail (the data after the needle) to its new place
        // Destination: key + jig_len
        // Source: tail_start (key + needle_len)
        // Copy tail_len + 1 bytes to include the terminating '\0'
        memmove(key + jig_len, tail_start, tail_len + 1);

        // COPY the jig into place
        memcpy(key, jig, jig_len);

        // Recompute correct length based on delta
        cur_len += delta;

        // Advance search pointer past the inserted jig to avoid re-matching the
        // newly inserted text and to continue searching the rest of the string.
        key = base + offset + jig_len;
	}

	return 0;
}

/*
 * This function has to do _five_ things:
 *     1. replace every "" with "
 *     2. replace every \n with `\n`
 *     3. replace every </b> and </i> with END
 *     4. replace every <b> with BOLD
 *     5. replace every <i> with ITALIC
 *
 * The first three are not too bad, but 4 and 5
 * are difficult because you are replacing 3 chars
 * with 4! You _must_ `realloc()` the field to
 * be able to insert an additional character else
 * there is the potential for a memory error!
 */
char *fix_text(char *text) {
	if(!text) return text;

	// Cut each stated needle with corresponding jig.
	static const char *needle_order[] = {"\"\"", "\\n", "</b>", "</i>", "<b>", "<i>"};
	static const char *jig_order[] = {"\"", "\n", END, END, BOLD, ITALIC};
	for(int i = 0; i < 6; i++) {
		keycutter(&text, needle_order[i], jig_order[i]);
	}
	return text;
}

/*
 * This short function simply frees both fields
 * and then the card itself
 */
void free_card(CARD_T *card) {
	// Name and Text are both alloc'd and need to be freed
	free(card->name);
	free(card->text);
	free(card);
}

void free_index(INDEX_T *index) {
	free(index->name);
	free(index);
}

/*
 * This is the tough one. There will be a lot of
 * logic in this function. Once you have the incoming
 * card's id and name, you should call `dupe_check()`
 * because if the card is a duplicate you have to
 * either abort parsing this one or remove the one
 * from the array so that this one can go at the end.
 *
 * To successfully parse the card text field, you
 * can either go through it (and remember not to stop
 * when you see two double-quotes "") or you can
 * parse backwards from the end of the line to locate
 * the _fifth_ comma.
 *
 * For the fields that are enum values, you have to
 * parse the field and then figure out which one of the
 * values it needs to be. Enums are just numbers!
 */

/* 	
 *	Parses a line into a card, then returns it if it
 *	needs to be added. Returns NULL if card doesn't need
 *	to be added and updates cards if card is a duplicate
 *	with a lower id.
 */
CARD_T *parse_card(char *line) {
	char *lbuf = line; // Let's not be destructive to line.
	// 2b. add the card to the array
	// TODO: Preserve sentinel card

	// Allocate space for a card
	// NOTE: calloc to zero out the memory
	// since there __may__ be garbage left
	// if we use malloc. Garbage would cause
	// print_card to crash. (Sometimes enums won't
	// be set and so would have garbage values).
	CARD_T *to_add = calloc(1, sizeof(CARD_T));

	/*
	*	Init id and name to run dupe check
	*/ 

	to_add->id = atoi(my_strsep(&lbuf, ","));

	/*
	 *	This needs an explanation as it is stupid.
	 *	Strip the first '"' of the name field. Then,
	 *	scan through lbuf to find the end of
	 *	the name field ("\",") and replace the '"'
	 *	with '\0'. Now lbuf _is_ the name field.
	 *	There is an edge case, however, that
	 *	text fields can be formatted like the text field.
	 *	So, run fix_text on the name. Finally,
	 *	move the lbuf pointer to ahead of the name
	 *	field.
	 */
	my_strsep(&lbuf, "\""); // This will be NULL
	char *name_endp = strstr(lbuf, "\",");
	name_endp[0] = '\0';
	to_add->name = strdup(lbuf);
	to_add->name = fix_text(to_add->name);
	lbuf = name_endp + 1;
	my_strsep(&lbuf, ","); // This will also be NULL

	/*
	 *	Now that we have found the id and name,
	 *	we can run the dupe_check to know if we
	 *	should continue parsing the card or not.
	 */
	int dupe_res = dupe_check(to_add->id, to_add->name);

	if(dupe_res == -1) {
		free(to_add->name); // Free name field
		free(to_add); // Free the card
		return NULL; // Not adding this card.
	}

	to_add->cost = atoi(my_strsep(&lbuf, ","));

	/*
	 *	The text field is next in the .csv file, but it
	 *	is hard to extract due to having no easy delims,
	 *	so we will start working backwards through the
	 *	line and deal with the text field last.
	 */

	// We are going to leave the line buffer behind here
	// to search from the end back with rstrsep().
	// This way, when we are finished finding the other
	// fields, lbuf will be the text field.
	char *endp = lbuf;

	// Run through the enum factory for the
	// first three, since they are all strings
	// formatted with '"' at their start and end
	for(int i = 0; i < 3; i++) {
		rstrsep(&endp, "\""); // Strip end '"'
		char *found = rstrsep(&endp, "\"");
		/* 
		 *	I'm sure there's a way to declare
		 *	an enum for this to make the code more
		 *	readable so that the value "i" isn't
		 *	being passed to enum_factory, but I can't
		 *	be asked tbh.
		*/
		enum_factory(found, to_add, i);
	}

	rstrsep(&endp, ","); // Avoids off by one
	char *health = rstrsep(&endp, ",");
	if(health != NULL) to_add->health = atoi(health);
	char *attack = rstrsep(&endp, ",");
	if(attack != NULL) to_add->attack = atoi(attack);
	
	/*
	 *	Okay, now lbuf should just be the text field
	 *	when read as a string. It _could_ be empty though.
	 */
	if(strcmp(lbuf, "") == 0) to_add->text = strdup("");
	else {
		lbuf[strlen(lbuf) - 1] = '\0'; // The end of lbuf will always be "...\",\0", so set the null terminator where we need it
		to_add->text = strdup(lbuf + 1); // The start of lbuf will always be "\"...", so skip the starting "
		to_add->text = fix_text(to_add->text);
	}
	if(dupe_res == NO_DUPE) {
		// New card found!
		return to_add;
	} else if(dupe_res >= 0) {
		// We found a duplicate, but it has a lower
		// id than the card already in cards. We want
		// the lower id card to replace the higher id
		// card. dupe_check set dupe_res to the index
		// of the higher id card, so replace it with
		// the lower id card

		// free the old card to avoid leaking its memory
        free_card(cards[dupe_res]);
		
		memmove(
			&cards[dupe_res],
			&cards[dupe_res + 1],
			(total_cards - dupe_res - 1) * sizeof(CARD_T*)
		);
		cards[total_cards - 1] = to_add;
	}
	return NULL;
}

// Factory for filling the enum fields. Used in parse_card
// Takes a string in the format of "\"Text\"" and formats
// it to the expected "Text", then figures out which enum
// it should be given the value of enum_type and updates
// the corresponding enum for the card 'to_add'
// (0:rarity, 1:class, 2:type)
void enum_factory(char *str, CARD_T *to_add, int enum_type) {
	// Safety first! (Some enum fields are optional!)
	if(str == NULL) return;

	// Figure out which enum to set
	switch(enum_type) {
		case 0: // RARITY
			for(int i = 0; i < NUM_RARITIES; i++) {
				if(strcasecmp(str, rarity_str[i]) == 0) {
					to_add->rarity = i;
					break;
				}
			}
			break;
		case 1: // CLASS
			for(int i = 0; i < NUM_CLASSES; i++) {
				if(strcasecmp(str, class_str[i]) == 0) {
					to_add->class = i;
					break;
				}
			}
			break;
		case 2: // TYPE
			for(int i = 0; i < NUM_TYPES; i++) {
				if(strcasecmp(str, type_str[i]) == 0) {
					to_add->type = i;
					break;
				}
			}
			break;
		default: 
			break;
	}
}

// Receives two CARD_T* and compares their names for qsort
int sortcompar(const void *a, const void *b) {	
	INDEX_T * const *pa = a;
	INDEX_T * const *pb = b;
	return strcmp((*pa)->name, (*pb)->name);
}

// Receives a string (name) and a member of cards to compare
int dupecompar(const void *a, const void *b) {
	CARD_T * const key = (CARD_T *) a;
	CARD_T * const *member = b;
	int result = strcmp(key->name, (*member)->name);
	return result;
}

// Reverse strsep so we can easily parse back to front.
// Functions like strsep, but in reverse.
char *rstrsep(char **stringp, const char *delim) {
    if (stringp == NULL || *stringp == NULL) return NULL;

    char *start = *stringp;
    char *end = start + strlen(start);   // point to the '\0' at end
    char *p = end;

    // Move backward until we find a delimiter or reach the start
    while (p > start && strchr(delim, *(p - 1)) == NULL) {
        p--;
    }

    if (p > start) {
        // Found a delimiter at p-1, replace it with '\0'
        *(p - 1) = '\0';
		*stringp = start;   // keep *stringp at the beginning
        // Return the substring after the last delimiter
        return p;
    } else {
        // No delimiter found: return the full string
        *stringp = NULL;
        return start;
    }
}
// ^^
// SIDE NOTE: God I hate LLMs. Ask it to do one simple thing
// and it can't even do that. Probably would have saved time
// implementing this myself.

/*
 * Because getting the card class centered is such
 * a chore, you can have this function for free :)
 */
void print_card(CARD_T *card) {
	printf("%-29s %2d\n", card->name, card->cost);
	unsigned length = 15 - strlen(class_str[card->class]);
	unsigned remainder = length % 2;
	unsigned margins = length / 2;
	unsigned left = 0;
	unsigned right = 0;
	if (remainder) {
		left = margins + 2;
		right = margins - 1;
	} else {
		left = margins + 1;
		right = margins - 1;
	}
	printf("%-6s %*s%s%*s %9s\n", type_str[card->type], left, "", class_str[card->class], right, "", rarity_str[card->rarity]);
	printf("--------------------------------\n");
	printf("%s\n", card->text);
	printf("--------------------------------\n");
	printf("%-16d%16d\n\n", card->attack, card->health);
}

